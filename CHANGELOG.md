# Changelog

All notable changes to this project will be documented in this file.

## [26.07.31]
### Added
- **Display Steuerung:** Das Display kann nun gezielt ein- und ausgeschaltet werden.
  - Doppelklick auf die Gerätetaste schaltet das Display um (Toggle).
  - Neue REST API Route `POST /api/display` (`{"state": "on"|"off"|"toggle"}`).
  - Neues MQTT Topic `[Prefix]/[UUID]/config/display` für Steuerbefehle (`ON`, `OFF`, `TOGGLE`).
