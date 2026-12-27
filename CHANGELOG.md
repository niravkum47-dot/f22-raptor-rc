# Changelog

All notable changes to the **F-22 Raptor RC Aircraft** project are documented
in this file.

## [0.1.0] - 2026-12-27

### Added
- Initial public repository organization with documentation (`docs/`),
  hardware cutting plans (`hardware/plans/`), ESP8266 flight controller sketch
  (`software/esp8266/F22_NX4_EVO/F22_NX4_EVO.ino`), and interactive web
  simulator (`website/`).
- Multi-license structure: `CERN-OHL-S-2.0` (hardware plans), `MIT` (original
  software & web code), and `CC BY 4.0` (original documentation), plus
  `THIRD_PARTY_NOTICES.md`.
- GitHub Actions workflow (`.github/workflows/pages.yml`) for deploying
  `website/` to GitHub Pages.
- Issue templates (`bug_report.yml`, `feature_request.yml`,
  `hardware_question.yml`), `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, and
  `SECURITY.md`.
- SVG favicon, SEO / Open Graph metadata, mobile responsive tweaks,
  accessibility labels, and RC project disclaimers in `website/index.html`.

### Changed
- Updated embedded 3D STL model in `website/index.html` to `F22Raptor.stl`
  (Blender 4.0.2 export, `41,250` triangles; noted as unverified third-party
  asset in `THIRD_PARTY_NOTICES.md`), corrected Blender Z-up to Three.js Y-up
  rotation, aligned twin exhaust particles to nozzle positions, and lowered the
  runway plane so the landing gear rests on the surface at `altitude = 0`.
