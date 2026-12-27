// =============================================================================
//  F22_NX4_EVO Flight Controller
//  Platform : ESP8266 (NodeMCU / Wemos D1 Mini)
//  Style    : NX4 EVO Stabilisation – Elevon (Delta/Flying-Wing) Mixing
//  Author   : Generated for RC F-22 Raptor build
// =============================================================================
//
//  HARDWARE WIRING SUMMARY
//  ───────────────────────
//  MPU-6050  SDA → D2 (GPIO4)
//            SCL → D1 (GPIO5)
//
//  RC INPUTS (PWM pulse, 1000–2000 µs)
//            CH1 Aileron   → D7 (GPIO13)
//            CH2 Elevator  → D8 (GPIO15)
//            CH3 Throttle  → D5 (GPIO14)
//            CH5 Mode Sw.  → D0 (GPIO16)
//
//  OUTPUTS
//            Left Elevon   → D4 (GPIO2)
//            Right Elevon  → D3 (GPIO0)
//            ESC / Throttle→ D6 (GPIO12)
//
//  FLIGHT MODES  (CH5 pulse)
//            < 1300 µs  →  PASSTHROUGH  (raw RC, no stabilisation)
//            1300–1700  →  STABILISE    (self-level / angle-hold)
//            > 1700 µs  →  STABILISE    (same – extend for acro later)
//
//  ELEVON MIXING (after stabilisation corrections are computed)
//      Left  = Neutral_Trim + PitchCorrection + RollCorrection
//      Right = Neutral_Trim - PitchCorrection + RollCorrection
//
//  WEB UI  →  192.168.4.1   SSID: F22_NX4_EVO
// =============================================================================

#include <Arduino.h>
#include <Wire.h>
#include <Servo.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>

// ─────────────────────────────────────────────────────────────────────────────
//  PIN DEFINITIONS
// ─────────────────────────────────────────────────────────────────────────────
#define PIN_RC_AIL      13   // D7  – CH1 Aileron
#define PIN_RC_ELE      15   // D8  – CH2 Elevator
#define PIN_RC_THR      14   // D5  – CH3 Throttle
#define PIN_RC_MODE     16   // D0  – CH5 Mode Switch

#define PIN_SERVO_LEFT   2   // D4  – Left  Elevon
#define PIN_SERVO_RIGHT  0   // D3  – Right Elevon
#define PIN_ESC         12   // D6  – ESC (throttle passthrough)

// ─────────────────────────────────────────────────────────────────────────────
//  LOOP TIMING
// ─────────────────────────────────────────────────────────────────────────────
#define LOOP_US         4000   // 250 Hz target loop period (µs)

// ─────────────────────────────────────────────────────────────────────────────
//  RC PULSE READING
// ─────────────────────────────────────────────────────────────────────────────
#define PULSEIN_TIMEOUT 25000  // µs – matches spec; returns 0 on no signal
#define RC_MIN          1000
#define RC_MID          1500
#define RC_MAX          2000

// ─────────────────────────────────────────────────────────────────────────────
//  MPU-6050  (I²C address 0x68, AD0 low)
// ─────────────────────────────────────────────────────────────────────────────
#define MPU_ADDR        0x68
#define MPU_PWR_MGMT_1  0x6B
#define MPU_GYRO_CFG    0x1B   // ±500 °/s  → reg value 0x08
#define MPU_ACCEL_CFG   0x1C   // ±4 g      → reg value 0x08
#define MPU_ACCEL_XOUT  0x3B   // first of 14 raw bytes

// Gyro sensitivity at ±500 °/s = 65.5 LSB/(°/s)
#define GYRO_SCALE      65.5f
// Accel sensitivity at ±4 g   = 8192 LSB/g
#define ACCEL_SCALE     8192.0f

// ─────────────────────────────────────────────────────────────────────────────
//  STABILISATION PARAMETERS
// ─────────────────────────────────────────────────────────────────────────────
// Complementary filter blending coefficient
// α close to 1.0 → trust gyro (fast response, slow drift)
// α close to 0.0 → trust accel (slow, noisy but no drift)
#define COMP_FILTER_ALPHA   0.98f

// Maximum angle the pilot's full stick deflection represents (degrees).
// Keeping this small avoids instant servo-maxing with proportional gains.
// A pilot pushing full elevator commands only ±3° of target pitch angle.
#define MAX_STICK_ANGLE     3.0f    // degrees

// Angle-hold (self-level) proportional gain.
// Error (degrees) × Hold_P_Gain → µs correction added to servo output.
// Start conservative; tune via web UI is not yet wired to this (extend if desired).
#define HOLD_P_GAIN         8.0f    // µs / degree  (example: 3° error → 24 µs)

// Maximum stabilisation correction we will ever send to the mixer (µs).
// Prevents the autopilot alone from rail-to-railing the servos.
#define MAX_CORRECTION      400.0f  // µs

// ─────────────────────────────────────────────────────────────────────────────
//  EEPROM LAYOUT
//  Magic number occupies bytes 0–3; settings start at byte 4.
// ─────────────────────────────────────────────────────────────────────────────
#define EEPROM_SIZE         64
#define EEPROM_MAGIC        0xF22E0001UL   // arbitrary tag; increment when layout changes

struct Settings {
    uint32_t  magic;            // must equal EEPROM_MAGIC
    int16_t   trimLeft;         // ±100 µs  added to left servo neutral
    int16_t   trimRight;        // ±100 µs  added to right servo neutral
    bool      revLeft;          // mechanical reverse left servo
    bool      revRight;         // mechanical reverse right servo
    bool      revPitch;         // invert stabilisation pitch correction
    bool      revRoll;          // invert stabilisation roll  correction
    float     maxStickAngle;    // degrees for full stick (default 3.0)
};

Settings cfg;   // live working copy

// ─────────────────────────────────────────────────────────────────────────────
//  OBJECTS
// ─────────────────────────────────────────────────────────────────────────────
Servo servoLeft;
Servo servoRight;
Servo escOut;

ESP8266WebServer server(80);

// ─────────────────────────────────────────────────────────────────────────────
//  FLIGHT STATE
// ─────────────────────────────────────────────────────────────────────────────
float   gRoll  = 0.0f;   // fused roll  angle  (degrees, + = right wing down)
float   gPitch = 0.0f;   // fused pitch angle  (degrees, + = nose up)

float   gyroOffsetX = 0.0f;
float   gyroOffsetY = 0.0f;
float   gyroOffsetZ = 0.0f;

bool    calibDone = false;

// Flight mode enumeration
enum FlightMode { MODE_PASSTHROUGH = 0, MODE_STABILISE = 1 };
FlightMode flightMode = MODE_PASSTHROUGH;

// Last loop timestamp (µs)
uint32_t lastLoopTime = 0;

// dt in seconds (computed each loop)
float dt = 0.004f;

// ─────────────────────────────────────────────────────────────────────────────
//  EEPROM helpers
// ─────────────────────────────────────────────────────────────────────────────
void loadSettings() {
    EEPROM.begin(EEPROM_SIZE);
    EEPROM.get(0, cfg);
    if (cfg.magic != EEPROM_MAGIC) {
        // Fresh board – initialise defaults
        cfg.magic         = EEPROM_MAGIC;
        cfg.trimLeft      = 0;
        cfg.trimRight     = 0;
        cfg.revLeft       = false;
        cfg.revRight      = false;
        cfg.revPitch      = false;
        cfg.revRoll       = false;
        cfg.maxStickAngle = MAX_STICK_ANGLE;
        EEPROM.put(0, cfg);
        EEPROM.commit();
    }
}

void saveSettings() {
    EEPROM.put(0, cfg);
    EEPROM.commit();
}

// ─────────────────────────────────────────────────────────────────────────────
//  MPU-6050 helpers
// ─────────────────────────────────────────────────────────────────────────────
void mpuWriteReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

void mpuInit() {
    mpuWriteReg(MPU_PWR_MGMT_1, 0x01);  // wake, use PLL with X-gyro clock
    delay(10);
    mpuWriteReg(MPU_GYRO_CFG,  0x08);   // ±500 °/s
    mpuWriteReg(MPU_ACCEL_CFG, 0x08);   // ±4 g
    delay(10);
}

// Read raw accel + gyro in one burst (14 bytes starting at 0x3B)
void mpuReadRaw(int16_t &ax, int16_t &ay, int16_t &az,
                int16_t &gx, int16_t &gy, int16_t &gz) {
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(MPU_ACCEL_XOUT);
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)14, (uint8_t)true);

    ax = (Wire.read() << 8) | Wire.read();
    ay = (Wire.read() << 8) | Wire.read();
    az = (Wire.read() << 8) | Wire.read();
    Wire.read(); Wire.read();  // temperature – discard
    gx = (Wire.read() << 8) | Wire.read();
    gy = (Wire.read() << 8) | Wire.read();
    gz = (Wire.read() << 8) | Wire.read();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Gyro offset calibration
//  Collect ~500 samples at rest and average them.
// ─────────────────────────────────────────────────────────────────────────────
void calibrateGyro() {
    const int N = 500;
    long sumX = 0, sumY = 0, sumZ = 0;
    int16_t ax, ay, az, gx, gy, gz;

    Serial.println(F("[CAL] Gyro calibration – keep the model STILL…"));
    for (int i = 0; i < N; i++) {
        mpuReadRaw(ax, ay, az, gx, gy, gz);
        sumX += gx;
        sumY += gy;
        sumZ += gz;
        delay(4);   // ~250 Hz pacing during cal
    }
    gyroOffsetX = (float)sumX / N;
    gyroOffsetY = (float)sumY / N;
    gyroOffsetZ = (float)sumZ / N;

    // Reset fused angles so we start level
    gRoll  = 0.0f;
    gPitch = 0.0f;
    calibDone = true;
    Serial.printf("[CAL] Done. offsets: X=%.2f Y=%.2f Z=%.2f\n",
                  gyroOffsetX, gyroOffsetY, gyroOffsetZ);
}

// ─────────────────────────────────────────────────────────────────────────────
//  IMU update  (complementary filter)
//
//  Complementary filter formula:
//    angle = α × (angle + gyroRate × dt) + (1 - α) × accelAngle
//
//  The gyro integration is fast and responsive but drifts over time.
//  The accelerometer gives a drift-free reference but is noisy.
//  Blending with α=0.98 weights the gyro heavily for quick dynamics
//  while the accel slowly corrects long-term drift.
// ─────────────────────────────────────────────────────────────────────────────
void updateIMU(float dtSec) {
    int16_t ax, ay, az, gx, gy, gz;
    mpuReadRaw(ax, ay, az, gx, gy, gz);

    // ── Gyro rates in °/s (subtract calibration offsets, then scale) ──
    float rateRoll  = (gx - gyroOffsetX) / GYRO_SCALE;   // °/s around X
    float ratePitch = (gy - gyroOffsetY) / GYRO_SCALE;   // °/s around Y
    // gz (yaw) not used for elevon stabilisation

    // ── Accelerometer angles (reference for low-frequency drift correction) ──
    // atan2 returns radians; convert to degrees.
    // Roll  = atan2(ay, az)  – rotation about the fore-aft axis
    // Pitch = atan2(-ax, az) – rotation about the lateral axis (nose up = +)
    float accelRoll  = atan2f((float)ay, (float)az) * (180.0f / M_PI);
    float accelPitch = atan2f(-(float)ax, (float)az) * (180.0f / M_PI);

    // ── Complementary filter blend ──
    gRoll  = COMP_FILTER_ALPHA * (gRoll  + rateRoll  * dtSec)
           + (1.0f - COMP_FILTER_ALPHA) * accelRoll;
    gPitch = COMP_FILTER_ALPHA * (gPitch + ratePitch * dtSec)
           + (1.0f - COMP_FILTER_ALPHA) * accelPitch;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Safe pulseIn wrapper
//  Returns RC_MID (1500) if the channel is dead / disconnected.
// ─────────────────────────────────────────────────────────────────────────────
inline uint16_t readRC(uint8_t pin) {
    uint32_t pulse = pulseIn(pin, HIGH, PULSEIN_TIMEOUT);
    if (pulse < 800 || pulse > 2200) return RC_MID;
    return (uint16_t)pulse;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Servo output helper
//  Applies mechanical reverse if requested, then constrains to 1000–2000 µs.
// ─────────────────────────────────────────────────────────────────────────────
inline void writeServo(Servo &srv, float us, bool reverse) {
    if (reverse) us = 3000.0f - us;   // mirror around 1500 µs centre
    us = constrain(us, (float)RC_MIN, (float)RC_MAX);
    srv.writeMicroseconds((int)us);
}

// ─────────────────────────────────────────────────────────────────────────────
//  HTML Web-UI (served from PROGMEM to spare heap)
// ─────────────────────────────────────────────────────────────────────────────
// NOTE: The HTML is split into two chunks only to avoid very long string
// literals; the content is sent as one logical page to the client.

const char HTML_HEAD[] PROGMEM = R"rawhtml(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>F-22 NX4 EVO</title>
<style>
  :root{--bg:#0d0d0d;--card:#1a1a2e;--accent:#4ecca3;--text:#e0e0e0;--warn:#ff6b6b;}
  *{box-sizing:border-box;margin:0;padding:0;}
  body{background:var(--bg);color:var(--text);font-family:'Segoe UI',sans-serif;padding:1rem;}
  h1{color:var(--accent);text-align:center;font-size:1.4rem;letter-spacing:2px;margin-bottom:.5rem;}
  .badge{display:inline-block;background:var(--accent);color:#000;font-weight:700;
         padding:.2rem .8rem;border-radius:12px;font-size:.85rem;margin-bottom:1rem;}
  .card{background:var(--card);border-radius:10px;padding:1rem;margin-bottom:1rem;
        border:1px solid #2a2a4a;}
  h2{color:var(--accent);font-size:.95rem;margin-bottom:.7rem;border-bottom:1px solid #2a2a4a;
     padding-bottom:.3rem;}
  label{display:block;margin:.4rem 0 .2rem;font-size:.85rem;color:#aaa;}
  input[type=number]{background:#111;border:1px solid #333;color:var(--text);
                     padding:.4rem;border-radius:6px;width:100%;}
  .row{display:flex;align-items:center;gap:.6rem;margin:.4rem 0;}
  .row label{margin:0;flex:1;}
  input[type=checkbox]{width:18px;height:18px;accent-color:var(--accent);}
  .btn{display:block;width:100%;padding:.8rem;margin-top:.6rem;border:none;
       border-radius:8px;font-size:1rem;font-weight:700;cursor:pointer;transition:.2s;}
  .btn-save{background:var(--accent);color:#000;}
  .btn-cal{background:#2a2a4a;color:var(--accent);border:1px solid var(--accent);}
  .btn:active{opacity:.7;}
  .info{font-size:.78rem;color:#666;margin-top:.3rem;}
</style>
</head>
<body>
<h1>&#9992; F-22 NX4 EVO</h1>
)rawhtml";

// The dynamic portion is built in the handler (mode badge + form values).

const char HTML_FOOT[] PROGMEM = R"rawhtml(
<script>
function calibrate(){
  fetch('/calibrate').then(r=>r.text()).then(t=>{alert(t);});
}
</script>
</body></html>
)rawhtml";

// ─────────────────────────────────────────────────────────────────────────────
//  Web server handlers
// ─────────────────────────────────────────────────────────────────────────────

// Helper: read a checked checkbox from POST body (returns false if absent)
bool postBool(const String &name) {
    return server.hasArg(name) && server.arg(name) == "on";
}

void handleRoot() {
    // Build the dynamic portion of the page
    String modeName;
    switch (flightMode) {
        case MODE_PASSTHROUGH: modeName = "PASSTHROUGH"; break;
        case MODE_STABILISE:   modeName = "STABILISE";   break;
        default:               modeName = "UNKNOWN";
    }

    String body = FPSTR(HTML_HEAD);

    // Flight-mode badge
    body += F("<div style='text-align:center'><span class='badge'>Mode: ");
    body += modeName;
    body += F("</span></div>");

    // IMU angles (live snapshot – refresh by reloading page)
    body += F("<div class='card'><h2>&#128268; IMU Angles (snapshot)</h2>");
    body += F("<div class='row'><label>Roll</label><span>");
    body += String(gRoll, 1);
    body += F("&deg;</span></div>");
    body += F("<div class='row'><label>Pitch</label><span>");
    body += String(gPitch, 1);
    body += F("&deg;</span></div></div>");

    // Calibrate button (calls /calibrate via fetch)
    body += F("<div class='card'><h2>&#128295; Calibration</h2>"
              "<button class='btn btn-cal' onclick='calibrate()'>Calibrate MPU</button>"
              "<p class='info'>Keep model stationary during calibration (~2 s).</p></div>");

    // Settings form
    body += F("<form method='POST' action='/save'>");

    // Servo Trims
    body += F("<div class='card'><h2>&#9881; Servo Trims (±100 µs)</h2>");
    body += F("<label>Left Servo Trim</label>"
              "<input type='number' name='trimLeft' min='-100' max='100' value='");
    body += cfg.trimLeft;
    body += F("'><label>Right Servo Trim</label>"
              "<input type='number' name='trimRight' min='-100' max='100' value='");
    body += cfg.trimRight;
    body += F("'></div>");

    // Mechanical Servo Reverses
    body += F("<div class='card'><h2>&#8596; Servo Reverse</h2>");
    body += F("<div class='row'><input type='checkbox' name='revLeft'");
    if (cfg.revLeft)  body += F(" checked");
    body += F("><label>Reverse Left Servo</label></div>");
    body += F("<div class='row'><input type='checkbox' name='revRight'");
    if (cfg.revRight) body += F(" checked");
    body += F("><label>Reverse Right Servo</label></div></div>");

    // Stabilisation Logic Reverses
    body += F("<div class='card'><h2>&#127755; Stabilisation Direction</h2>");
    body += F("<div class='row'><input type='checkbox' name='revPitch'");
    if (cfg.revPitch) body += F(" checked");
    body += F("><label>Reverse Pitch Logic</label></div>");
    body += F("<div class='row'><input type='checkbox' name='revRoll'");
    if (cfg.revRoll)  body += F(" checked");
    body += F("><label>Reverse Roll Logic</label></div></div>");

    // Max Stick Angle
    body += F("<div class='card'><h2>&#127919; Stick Scale</h2>"
              "<label>Max Stick Angle (degrees)</label>"
              "<input type='number' name='maxStick' min='0.5' max='15' step='0.5' value='");
    body += String(cfg.maxStickAngle, 1);
    body += F("'><p class='info'>Full stick deflection = this many degrees target angle.</p></div>");

    // Save button
    body += F("<button type='submit' class='btn btn-save'>&#128190; Save Settings</button>"
              "</form>");
    body += FPSTR(HTML_FOOT);

    server.send(200, F("text/html"), body);
}

void handleSave() {
    // Parse POST parameters and store into cfg
    if (server.hasArg("trimLeft"))
        cfg.trimLeft  = (int16_t)constrain(server.arg("trimLeft").toInt(),  -100, 100);
    if (server.hasArg("trimRight"))
        cfg.trimRight = (int16_t)constrain(server.arg("trimRight").toInt(), -100, 100);
    if (server.hasArg("maxStick"))
        cfg.maxStickAngle = constrain(server.arg("maxStick").toFloat(), 0.5f, 15.0f);

    cfg.revLeft  = postBool("revLeft");
    cfg.revRight = postBool("revRight");
    cfg.revPitch = postBool("revPitch");
    cfg.revRoll  = postBool("revRoll");

    saveSettings();

    // Redirect back to the root page
    server.sendHeader("Location", "/");
    server.send(303);
}

void handleCalibrate() {
    calibrateGyro();
    server.send(200, "text/plain", "Calibration complete.");
}

// ─────────────────────────────────────────────────────────────────────────────
//  SETUP
// ─────────────────────────────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    Serial.println(F("\n[BOOT] F-22 NX4 EVO Flight Controller"));

    // ── I²C ──────────────────────────────────────────────────────────────────
    Wire.begin(4, 5);   // SDA=GPIO4 (D2), SCL=GPIO5 (D1)
    Wire.setClock(400000);   // 400 kHz fast mode

    // ── EEPROM / Settings ─────────────────────────────────────────────────────
    loadSettings();
    Serial.printf("[CFG] trimL=%d trimR=%d revL=%d revR=%d revP=%d revRo=%d maxStick=%.1f\n",
                  cfg.trimLeft, cfg.trimRight,
                  cfg.revLeft, cfg.revRight,
                  cfg.revPitch, cfg.revRoll,
                  cfg.maxStickAngle);

    // ── MPU-6050 ──────────────────────────────────────────────────────────────
    mpuInit();
    calibrateGyro();

    // ── Servo / ESC attachment ────────────────────────────────────────────────
    // Use 50 Hz (standard servo/ESC PWM refresh)
    servoLeft.attach(PIN_SERVO_LEFT,  RC_MIN, RC_MAX);
    servoRight.attach(PIN_SERVO_RIGHT, RC_MIN, RC_MAX);
    escOut.attach(PIN_ESC,            RC_MIN, RC_MAX);

    // Initialise outputs to neutral / low-throttle safe state
    servoLeft.writeMicroseconds(RC_MID);
    servoRight.writeMicroseconds(RC_MID);
    escOut.writeMicroseconds(RC_MIN);   // ESC arm pulse

    // ── RC Input Pins ─────────────────────────────────────────────────────────
    // pulseIn is used in the loop; just ensure they are inputs
    pinMode(PIN_RC_AIL,  INPUT);
    pinMode(PIN_RC_ELE,  INPUT);
    pinMode(PIN_RC_THR,  INPUT);
    pinMode(PIN_RC_MODE, INPUT);

    // ── Wi-Fi Access Point ────────────────────────────────────────────────────
    WiFi.mode(WIFI_AP);
    WiFi.softAP("F22_NX4_EVO");   // open AP, no password
    Serial.print(F("[WIFI] AP up. IP: "));
    Serial.println(WiFi.softAPIP());

    // ── Web Server Routes ─────────────────────────────────────────────────────
    server.on("/",          HTTP_GET,  handleRoot);
    server.on("/save",      HTTP_POST, handleSave);
    server.on("/calibrate", HTTP_GET,  handleCalibrate);
    server.begin();
    Serial.println(F("[HTTP] Server started on port 80"));

    // ── Seed loop timer ───────────────────────────────────────────────────────
    lastLoopTime = micros();
    Serial.println(F("[BOOT] Setup complete. Entering control loop."));
}

// ─────────────────────────────────────────────────────────────────────────────
//  MAIN LOOP  – Target 250 Hz (4000 µs / iteration)
// ─────────────────────────────────────────────────────────────────────────────
void loop() {
    // ────────────────────────────────────────────────────────────────────────
    //  1. ENFORCE LOOP TIMING
    //     Busy-wait until 4000 µs have elapsed since last iteration.
    //     This keeps dt consistent for the complementary filter.
    // ────────────────────────────────────────────────────────────────────────
    uint32_t now;
    do {
        now = micros();
        // Service the web server during the idle wait so Wi-Fi stays responsive
        server.handleClient();
    } while ((uint32_t)(now - lastLoopTime) < LOOP_US);

    // Compute actual elapsed time (seconds) – should be ≈ 0.004 s
    dt = (float)((uint32_t)(now - lastLoopTime)) / 1.0e6f;
    dt = constrain(dt, 0.001f, 0.02f);   // safety clamp: never < 1 ms or > 20 ms
    lastLoopTime = now;

    // ────────────────────────────────────────────────────────────────────────
    //  2. READ RC CHANNELS
    //     pulseIn blocks until a rising edge is seen or timeout expires.
    //     With PULSEIN_TIMEOUT=25000 µs this is safe at 250 Hz because
    //     standard RC PWM runs at 50 Hz (20 ms period); we'll catch the pulse
    //     within a few loop iterations.  On timeout, readRC() returns RC_MID.
    // ────────────────────────────────────────────────────────────────────────
    uint16_t rcAil  = readRC(PIN_RC_AIL);    // CH1: 1000 (left) – 2000 (right)
    uint16_t rcEle  = readRC(PIN_RC_ELE);    // CH2: 1000 (down)  – 2000 (up)
    uint16_t rcThr  = readRC(PIN_RC_THR);    // CH3: 1000 (idle)  – 2000 (full)
    uint16_t rcMode = readRC(PIN_RC_MODE);   // CH5: < 1300 = passthrough, ≥ 1300 = stab

    // ────────────────────────────────────────────────────────────────────────
    //  3. DETERMINE FLIGHT MODE
    // ────────────────────────────────────────────────────────────────────────
    flightMode = (rcMode < 1300) ? MODE_PASSTHROUGH : MODE_STABILISE;

    // ────────────────────────────────────────────────────────────────────────
    //  4. UPDATE IMU  (always, so angles stay current even in passthrough)
    // ────────────────────────────────────────────────────────────────────────
    updateIMU(dt);

    // ────────────────────────────────────────────────────────────────────────
    //  5. COMPUTE PITCH & ROLL CORRECTIONS
    //
    //  In PASSTHROUGH mode the corrections are zero – servo outputs follow
    //  the RC sticks directly with no autopilot intervention.
    //
    //  In STABILISE (angle-hold) mode:
    //
    //  Step A – Map stick to target angle
    //    The stick ranges 1000–2000 µs around a centre of 1500 µs, giving a
    //    ±500 µs deviation. We map ±500 µs → ±cfg.maxStickAngle degrees.
    //    This means a pilot at full deflection is only *commanding* a small
    //    bank / pitch angle, not a large servo deflection directly.
    //
    //  Step B – Calculate error
    //    error = target_angle − current_angle
    //    A positive error means the model is MORE level than commanded
    //    and we need to deflect the surface to increase the angle.
    //
    //  Step C – Proportional correction
    //    correction_µs = error × HOLD_P_Gain
    //    This is added to the mixer. The gain maps degrees of error to µs
    //    of servo travel, so at HOLD_P_GAIN=8 a 3° error → 24 µs correction.
    //
    //  Logic Reverse flags allow correcting for sensor mount orientation
    //  without physically re-wiring.
    // ────────────────────────────────────────────────────────────────────────
    float pitchCorrection = 0.0f;
    float rollCorrection  = 0.0f;

    if (flightMode == MODE_STABILISE) {

        // ── A: Stick position → target angle (degrees) ──
        // (rcEle - 1500) ranges −500 to +500 µs
        float targetPitch = ((float)rcEle - RC_MID)
                            / 500.0f              // normalise to −1 … +1
                            * cfg.maxStickAngle;  // scale to ±maxStickAngle °

        float targetRoll  = ((float)rcAil - RC_MID)
                            / 500.0f
                            * cfg.maxStickAngle;

        // ── B: Angle error ──
        float pitchError = targetPitch - gPitch;
        float rollError  = targetRoll  - gRoll;

        // ── C: Proportional correction (µs) ──
        pitchCorrection = pitchError * HOLD_P_GAIN;
        rollCorrection  = rollError  * HOLD_P_GAIN;

        // ── D: Apply logic reverses (direction of sensor vs airframe) ──
        if (cfg.revPitch) pitchCorrection = -pitchCorrection;
        if (cfg.revRoll)  rollCorrection  = -rollCorrection;

        // ── E: Limit maximum autopilot authority ──
        pitchCorrection = constrain(pitchCorrection, -MAX_CORRECTION, MAX_CORRECTION);
        rollCorrection  = constrain(rollCorrection,  -MAX_CORRECTION, MAX_CORRECTION);

    } else {
        // PASSTHROUGH – pass stick directly to mixer with no angle-hold.
        // Map the stick's ±500 µs deviation straight through.
        pitchCorrection = (float)rcEle - RC_MID;   // ±500 µs
        rollCorrection  = (float)rcAil - RC_MID;   // ±500 µs
    }

    // ────────────────────────────────────────────────────────────────────────
    //  6. ELEVON MIXING
    //
    //  The F-22 uses combined aileron+elevator (elevon) surfaces.
    //  A single surface must move for BOTH pitch and roll commands.
    //
    //  Convention (with nose pointing away from you):
    //    Pitch UP   → both elevons trail-edge DOWN (reflex – nose pitches up)
    //    Roll RIGHT → left elevon DOWN, right elevon UP
    //
    //  Neutral position: 1500 µs + individual trim offset
    //
    //  Left  = Neutral + PitchCorrection + RollCorrection
    //  Right = Neutral - PitchCorrection + RollCorrection
    //
    //  Note the sign on Pitch is OPPOSITE for the two surfaces –
    //  this is what creates the pitch moment when both are deflected
    //  equally, while roll inputs cancel on one and add on the other.
    // ────────────────────────────────────────────────────────────────────────
    float neutralLeft  = RC_MID + cfg.trimLeft;
    float neutralRight = RC_MID + cfg.trimRight;

    float leftOut  = neutralLeft  + pitchCorrection + rollCorrection;
    float rightOut = neutralRight - pitchCorrection + rollCorrection;

    // ── Constrain to legal servo range ──
    leftOut  = constrain(leftOut,  (float)RC_MIN, (float)RC_MAX);
    rightOut = constrain(rightOut, (float)RC_MIN, (float)RC_MAX);

    // ────────────────────────────────────────────────────────────────────────
    //  7. WRITE SERVO OUTPUTS
    //     writeServo() applies mechanical reverse before constraining.
    // ────────────────────────────────────────────────────────────────────────
    writeServo(servoLeft,  leftOut,  cfg.revLeft);
    writeServo(servoRight, rightOut, cfg.revRight);

    // ────────────────────────────────────────────────────────────────────────
    //  8. THROTTLE PASSTHROUGH  (always direct – no mixing or hold applied)
    // ────────────────────────────────────────────────────────────────────────
    uint16_t thrOut = (uint16_t)constrain((int)rcThr, RC_MIN, RC_MAX);
    escOut.writeMicroseconds(thrOut);

    // ────────────────────────────────────────────────────────────────────────
    //  9. SERIAL TELEMETRY  (print at ~10 Hz to avoid UART overhead)
    //     Comment out if not needed; it has no effect on servo timing.
    // ────────────────────────────────────────────────────────────────────────
    static uint32_t lastPrint = 0;
    if ((uint32_t)(micros() - lastPrint) > 100000UL) {  // every 100 ms
        lastPrint = micros();
        Serial.printf("MODE:%s  Roll:%.1f  Pitch:%.1f  "
                      "Ail:%d Ele:%d Thr:%d  "
                      "L:%.0f R:%.0f  dt:%.2fms\n",
                      (flightMode == MODE_STABILISE) ? "STAB" : "PASS",
                      gRoll, gPitch,
                      rcAil, rcEle, rcThr,
                      leftOut, rightOut,
                      dt * 1000.0f);
    }
}
// =============================================================================
//  END OF FILE
// =============================================================================
