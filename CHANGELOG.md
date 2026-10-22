# Changelog

Alle nennenswerten Änderungen an diesem Projekt werden hier dokumentiert.
Format nach [Keep a Changelog](https://keepachangelog.com/de/1.1.0/),
Versionierung nach [Semantic Versioning](https://semver.org/lang/de/).

## [Unveröffentlicht]

### Hinzugefügt
- `ITM_SendString()` gibt einen nullterminierten String über SWO auf ITM-Kanal 0 aus.
- `ITM_SendNumber()` gibt eine vorzeichenbehaftete Ganzzahl als Dezimalzahl aus.
- `ITM_SendFloat()` gibt eine Gleitkommazahl mit wählbarer Anzahl Nachkommastellen kaufmännisch gerundet aus.
- Farbige Ausgabe im SWO-Viewer über die Markierungen `#GRN#`, `#RED#` und `#ORG#` im String.
- Debug-Symbol `DEBUG_SERIALWIREOUTPUT`, das die Ausgaben einschaltet und bei gesetztem `DEBUG` automatisch definiert wird. Ohne das Symbol sind die Funktionen leer.
- Versions-Defines `SERIALWIREOUTPUT_MAJOR`, `_MINOR`, `_PATCH` und `_DEV` in `serialwireoutput.h`.
- README mit Beschreibung, API und Einrichtung von SWO in CubeMX und STM32CubeIDE.

[Unveröffentlicht]: https://github.com/Diveturtle93/STM32_SerialWireDebug/commits/develop
