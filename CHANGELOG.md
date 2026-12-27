# Changelog

All notable changes to the **F-22 Raptor RC Aircraft** project are documented
in this file.

## [0.1.3] - 2026-12-27

### Added
- Embedded the project build video (`https://youtu.be/C3R4nI-xnSY`, privacy-enhanced
  `youtube-nocookie.com` iframe with fallback link) in `website/index.html` and
  linked it from `README.md`, `docs/media-credits.md`, and `docs/development-log.md`.

## [0.1.2] - 2026-12-27

### Fixed
- Placed the standard **MIT License** verbatim in root `LICENSE` so GitHub's
  license detector recognizes `MIT` instead of `Other` / `NOASSERTION`.
- Moved the multi-license directory breakdown to `LICENSING.md` and added
  per-directory `LICENSE` files (`software/LICENSE`, `hardware/plans/LICENSE`,
  `docs/LICENSE`, `media/LICENSE`).

## [0.1.1] - 2026-12-27

### Added
- Added 5 real aircraft build photographs (EXIF metadata stripped) to
  `media/images/` and `website/assets/images/` under **CC BY 4.0**.
- Added a responsive **Real Aircraft Build Gallery** section with click-to-zoom
  lightbox and `og:image` preview tag to `website/index.html`.
- Embedded the build photo gallery in `README.md` and recorded verified photo
  hardware markings (`A2212/6T 2200KV` motor, `GY-521` IMU module, red 3-blade
  pusher prop, yellow `XT60` connector, perfboard carrier, blue micro servos).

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
