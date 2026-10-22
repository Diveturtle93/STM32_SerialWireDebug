//----------------------------------------------------------------------
// Titel	:	serialwireoutput.c
//----------------------------------------------------------------------
// Sprache	:	C
// Datum	:	22.08.2025
// Autor	:	Diveturtle93
// Projekt	:	Serial Wire Output, Serial Wire Debug
// Quelle	:	
//----------------------------------------------------------------------

// Einfuegen der standard Include-Dateien
//----------------------------------------------------------------------

//----------------------------------------------------------------------

// Einfuegen der STM Include-Dateien
//----------------------------------------------------------------------
#include "main.h"
//----------------------------------------------------------------------

// Einfuegen der eigenen Include-Dateien
//----------------------------------------------------------------------
#include "serialwireoutput.h"
//----------------------------------------------------------------------

// Variablen definieren
//----------------------------------------------------------------------

//----------------------------------------------------------------------

// Debug Nachricht ueber SWO senden
// Nachricht SWO ITM Data Console
// Core Clock := Maximalfrequenz ; HCLK fuer Serial Wire Viewer
// Im String #GRN# oder #RED# oder #ORG# erscheint die Nachricht in einer Farbe
//----------------------------------------------------------------------
void ITM_SendString (char *text)
{
#ifdef DEBUG_SERIALWIREOUTPUT
	// So lange *text != '\0', also ungleich dem "String-Endezeichen(Terminator)"
	while (*text)															// Starte Pointerschleife
	{
		ITM_SendChar(*text);												// Sende ITM Zeichen
		text++;																// Pointer hochzaehlen
	}
#endif
}
//----------------------------------------------------------------------

// Debug Nummer ueber SWO senden
//----------------------------------------------------------------------
void ITM_SendNumber (long number)
{
#ifdef DEBUG_SERIALWIREOUTPUT
	// Variablen definieren
	unsigned char buf[8 * sizeof(long)];
	unsigned int i = 0;

	// Wenn Nummer 0 ist
	if (number == 0)
	{
		ITM_SendChar('0');													// Sende 0
		return;																// Beende Funktion
	}

	// Wenn Zahl negativ ist
	if (number < 0)
	{
		ITM_SendChar('-');													// Vorzeichen senden
		number = number * -1;												// Nummer invertieren
	}

	// Berechne Ziffern bis Zahl 0 ist
	while (number > 0)
	{
		// Ziffern in Puffer schreiben
		buf[i++] = number % 10;												// Rest berechnen
		number = number / 10;												// Dividiere durch 10
	}

	// Sende Zeichen
	for (; i > 0; i--)
	{
		ITM_SendChar('0' + buf[i-1]);
	}
#endif
}
//----------------------------------------------------------------------

// Debug Float ueber SWO senden
//----------------------------------------------------------------------
void ITM_SendFloat (double number, int digits)
{
#ifdef DEBUG_SERIALWIREOUTPUT
	int i = 0;

	// Wenn Zahl negativ ist
	if (number < 0.0)
	{
		ITM_SendChar('-');													// Vorzeichen senden
		number = number * -1;												// Nummer invertieren
	}

	// Runde Zahl auf die angegebene Nachkommazahl, (1.999, 2) wird als "2.00" angezeigt
	double rounding = 0.5;

	// Schleife mit anzahl Nachkommastellen
	for (i = 0; i < digits; i++)
	{
		rounding = rounding / 10.0;
	}

	number = number + rounding;

	// Ziehe Integer Wert aus der Zahl
	unsigned long int_part = (unsigned long) number;						// Integerwert in Float formatieren
	double remainder = (double)(number - (double)int_part);					// Nachkommastellen isolieren
	ITM_SendNumber(int_part);												// Sende Integerwert

	// Wenn Nachkommastellen groesser 0 ist
	if (digits > 0)
	{
		ITM_SendChar('.');													// Sende Dezimalpunkt
	}

	int toprint;

	// Solange Ziffern senden wie Nachkommastellen benoetigt werden
	while (digits-- > 0)
	{
		remainder = remainder * 10.0;										// Nachkommastelle in Integer umrechnen
		toprint = (int)remainder;											// Nachkommastelle in Integer umrechnen
		ITM_SendNumber(toprint);											// Sende Ziffer
		remainder = remainder - toprint;									// Integerwerte aus Float rausrechnen
	}
#endif
}
//----------------------------------------------------------------------
