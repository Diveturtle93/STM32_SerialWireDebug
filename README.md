# STM32 Serial Wire Debug

Eine schlanke C-Bibliothek für STM32-Mikrocontroller, die Debug-Ausgaben über den SWO-Pin
(Serial Wire Output) des SWD-Interfaces ermöglicht. Die Ausgaben erscheinen direkt in der
SWO-Konsole des Debuggers (z. B. SWV ITM Data Console in STM32CubeIDE) und erfordern keine
zusätzliche UART-Schnittstelle.

## Beschreibung

Die Bibliothek stellt drei Funktionen bereit, um Strings, vorzeichenbehaftete Ganzzahlen
und Gleitkommazahlen über den ITM-Kanal 0 auszugeben. Alle Ausgaben sind an das
Präprozessorsymbol `DEBUG_SERIALWIREOUTPUT` gebunden. Ohne das Symbol sind die
Funktionsrümpfe leer und es findet keine Ausgabe statt.

Das Symbol `DEBUG_SERIALWIREOUTPUT` wird automatisch definiert, sobald das Symbol `DEBUG`
gesetzt ist (z. B. durch die Debug-Buildkonfiguration in STM32CubeIDE). Es kann alternativ
auch manuell definiert werden.

Zusätzlich unterstützt die Bibliothek farbige Ausgaben im SWO-Viewer durch die Verwendung
von Farbmarkierungen im String.

## Dateien

| Datei                | Beschreibung                                                    |
|----------------------|-----------------------------------------------------------------|
| `serialwireoutput.h` | Funktionsdeklarationen, Debug-Symbole und Versions-Defines      |
| `serialwireoutput.c` | Implementierung der drei Ausgabefunktionen                      |

## Farbige Ausgaben

Der SWO-Viewer unterstützt farbige Textdarstellung. Dazu werden Farbmarkierungen direkt in den
String eingefügt:

| Markierung | Farbe  |
|------------|--------|
| `#GRN#`    | Grün   |
| `#RED#`    | Rot    |
| `#ORG#`    | Orange |

Beispiel:

```c
ITM_SendString("#GRN#Initialisierung abgeschlossen\n");
ITM_SendString("#RED#Fehler aufgetreten!\n");
```

## API

```c
void ITM_SendString (char *text);                  // String über SWO ausgeben
void ITM_SendNumber (long number);                 // Vorzeichenbehaftete Ganzzahl ausgeben
void ITM_SendFloat (double number, int digits);    // Gleitkommazahl mit n Nachkommastellen ausgeben
```

Alle Funktionen geben nur etwas aus, wenn `DEBUG_SWO` definiert ist. Andernfalls sind sie leer.

## Verwendung

### 1. Dateien einbinden

`serialwireoutput.h` und `serialwireoutput.c` in das STM32-Projekt kopieren und den Header einbinden:

```c
#include "serialwireoutput.h"
```

### 2. SWO in CubeMX aktivieren

Im CubeMX unter „System Core → SYS" den Debug-Modus auf „Trace Asynchronous Sw" stellen.
Damit wird der SWO-Pin aktiviert.

### 3. SWO-Takt konfigurieren

In STM32CubeIDE unter „Run/Debug Configurations → Debugger → Serial Wire Viewer (SWV)" SWV
aktivieren und den Core Clock auf die tatsächliche Systemtaktfrequenz einstellen (z. B. 216 MHz
bei STM32F7). Nur so werden die Daten korrekt empfangen.

### 4. Funktionen aufrufen

```c
ITM_SendString("Hallo Welt\n");

ITM_SendNumber(-42);

ITM_SendFloat(3.14159, 4);    // Ausgabe: 3.1416 (gerundet auf 4 Nachkommastellen)
```

### 5. Ausgabe anzeigen

In STM32CubeIDE die SWV ITM Data Console öffnen: „Window → Show View → SWV → SWV ITM Data Console".
Kanal 0 aktivieren und die Aufzeichnung starten.

## Hinweise

- `ITM_SendChar()` wird intern verwendet und stammt aus CMSIS (`core_cm*.h`), das über `main.h`
eingebunden wird. Sie muss nicht separat eingebunden werden.
- Ist der ITM oder Kanal 0 nicht freigeschaltet (z. B. ohne laufende SWV-Aufzeichnung), kehrt
`ITM_SendChar()` sofort zurück. Das Programm läuft dann ohne Ausgabe weiter.
- Ist der ITM freigeschaltet, wartet `ITM_SendChar()` je Zeichen, bis der Kanal frei ist. Die
Ausgabe ist damit blockierend und dauert umso länger, je niedriger der SWO-Takt ist.
- Ohne `DEBUG_SERIALWIREOUTPUT` bleiben die Aufrufe und die übergebenen Strings im Programm,
solange der Compiler sie nicht entfernt (z. B. mit Link-Time-Optimization).
- `ITM_SendFloat()` rundet die Ausgabe kaufmännisch auf die angegebene Anzahl Nachkommastellen.
Der Ganzzahlanteil muss in einen `long` passen.
- Ausgaben aus Interrupt-Service-Routinen sind möglich, sollten aber kurz bleiben, da sie
blockieren und sich mit Ausgaben aus der Hauptschleife zeichenweise vermischen können.

## Abhängigkeiten

- `main.h` – STM32 HAL (bindet CMSIS mit der Funktion `ITM_SendChar` ein)

## Lizenz

Dieses Projekt steht unter der [GPL-3.0 Lizenz](LICENSE).
