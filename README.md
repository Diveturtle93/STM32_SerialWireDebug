# STM32 Serial Wire Debug
 
Eine schlanke C-Bibliothek für STM32-Mikrocontroller, die Debug-Ausgaben über den SWO-Pin
(Serial Wire Output) des SWD-Interfaces ermöglicht. Die Ausgaben erscheinen direkt in der
ITM Data Console des Debuggers (z. B. STM32CubeIDE oder Ozone) und erfordern keine
zusätzliche UART-Schnittstelle.
 
## Beschreibung
 
Die Bibliothek stellt drei Funktionen bereit, um Strings, vorzeichenbehaftete Ganzzahlen
und Gleitkommazahlen über den ITM-Kanal auszugeben. Alle Ausgaben sind an das Präprozessorsymbol
`DEBUG_SWO` gebunden und werden im Release-Build automatisch vollständig entfernt – es
entsteht kein Overhead im Produktivcode.
 
Das Symbol `DEBUG_SWO` wird automatisch definiert, sobald das Symbol `DEBUG` gesetzt ist
(z. B. durch die Debug-Buildkonfiguration in STM32CubeIDE). Es kann alternativ auch manuell
definiert werden.
 
Zusätzlich unterstützt die Bibliothek farbige Ausgaben im SWO-Viewer durch die Verwendung
von Farbmarkierungen im String.
 
## Dateien
 
| Datei                   | Beschreibung                                        |
|-------------------------|-----------------------------------------------------|
| `serialwireoutput.h`    | Header mit Funktionsdeklarationen und Makrodefinition für `DEBUG_SWO` |
| `serialwireoutput.c`    | Implementierung der drei Ausgabefunktionen          |
 
## API
 
```c
void ITM_SendString(char *text);                  // String über SWO ausgeben
void ITM_SendNumber(long number);                 // Vorzeichenbehaftete Ganzzahl ausgeben
void ITM_SendFloat(double number, int digits);    // Gleitkommazahl mit n Nachkommastellen ausgeben
```
 
Alle Funktionen sind nur aktiv, wenn `DEBUG_SWO` definiert ist. Andernfalls werden sie vom
Compiler vollständig wegoptimiert.
 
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
 
In STM32CubeIDE unter „Run/Debug Configurations → Debugger → Serial Wire Viewer (SWV)" den Core
Clock auf die tatsächliche Systemtaktfrequenz einstellen (z. B. 216 MHz bei STM32F7). Nur so werden
die Daten korrekt empfangen.
 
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
 
- `ITM_SendChar()` wird intern verwendet und stammt aus `main.h` (ARM Cortex-M CMSIS-Definition).
Sie muss nicht separat eingebunden werden.
- `ITM_SendFloat()` rundet die Ausgabe kaufmännisch auf die angegebene Anzahl Nachkommastellen.
- Ausgaben aus Interrupt-Service-Routinen sind technisch möglich, sollten aber auf ein Minimum
beschränkt werden, da das ITM-Interface bei hoher Last Zeichen verlieren kann.

## Abhängigkeiten
 
- `main.h` – STM32 HAL (enthält die CMSIS-Funktion `ITM_SendChar`)

## Lizenz
 
Dieses Projekt steht unter der [GPL-3.0 Lizenz](LICENSE).
