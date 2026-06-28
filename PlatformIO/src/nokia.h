#ifndef NOKIA_H

#define NOKIA_H


#include <stdint.h>
// #include <avr/pgmspace.h>
#include "pitches.h"


const uint16_t nokiaTheme[] PROGMEM = {
  // Nokia Ringtone 
  // Score available at https://musescore.com/user/29944637/scores/5266155
  
  NOTE_E5, 8, NOTE_D5, 8, NOTE_FS4, 4, NOTE_GS4, 4, 
  NOTE_CS5, 8, NOTE_B4, 8, NOTE_D4, 4, NOTE_E4, 4, 
  NOTE_B4, 8, NOTE_A4, 8, NOTE_CS4, 4, NOTE_E4, 4,
  NOTE_A4, 2, 
};


const int nokiaLength = sizeof(nokiaTheme) / sizeof(nokiaTheme[0]);
const int nokiaTempo = 180;


#endif