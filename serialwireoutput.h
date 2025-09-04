//----------------------------------------------------------------------
// Titel	:	serialwireoutput.h
//----------------------------------------------------------------------
// Sprache	:	C
// Datum	:	22.08.2025
// Version	:	1.0
// Autor	:	Diveturtle93
// Projekt	:	Serial Wire Output, Serial Wire Debug
// Quelle	:	
//----------------------------------------------------------------------

// Dateiheader definieren
//----------------------------------------------------------------------
#ifndef INC_SERIALWIREOUTPUT_H_
#define INC_SERIALWIREOUTPUT_H_
//----------------------------------------------------------------------

// Definiere Debug Symbol
//----------------------------------------------------------------------
#ifdef DEBUG
	#define DEBUG_SWO
#endif
//----------------------------------------------------------------------

// Funktionen definieren
//----------------------------------------------------------------------
void ITM_SendString(char *text);
void ITM_SendNumber(long number);
void ITM_SendFloat(double number, int digits);
//----------------------------------------------------------------------

#endif /* INC_SERIALWIREOUTPUT_H_ */
//----------------------------------------------------------------------
