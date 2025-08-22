# Serial-Wire-Debug
Diese Bibliothek erstellt Funktionen, die auf Debug-Ebene eine weiter Möglichkeit bieten, mit dem
Mikrocontroller zu Kommunizieren. Dabei wird der Pin SWO benötigt, über den dann serial die Daten
ausgelesen werden können.

Es werden drei Funktionen über die Bibliothek zur Verfügung gestellt. Diese geben einmal einen
String, eine vorzeichenbehaftete ganze Zahl oder eine vorzeichenbehaftete Gleitkommazahl aus.

 - ITM_SendString
 - ITM_SendNumber
 - ITM_SendFloat

Die Funktionen geben nur dann eine Ausgabe aus, wenn im Programm sowohl das Symbol DEBUG als auch
das Symbol DEBUG_SWO definiert wurden. Zusätzlich unterstützt die SWO Anzeige drei weitere
Textfarben. Diese müssen einfach bei einem String vorher hizugefügt werden.

Die Funktion ITM_SendChar welche benötigt wird, kommt aus der Header-Datei main.h.
Diese Funktion ist in den Mikrocontroller spezifischen Header-Dateien definiert.