#include "mario.h"

#include "ngguu.h"

#include "hp.h"


#define buzzerPin 8


String keyPress = "";


bool stopSong = false;


void playSong(const uint16_t* song, int length, int tempo) {

  int wholenote = (60000 * 4) / tempo;

  stopSong = false;


  for (int i = 0; i < length; i += 2) {

    // Check for "100" to stop song

    if (Serial.available() > 0) {

      String input = Serial.readStringUntil('\n');

      input.trim();

      if (input == "100") {

        stopSong = true;

        break;

      }

    }


    int note = pgm_read_word(&song[i]);

    int divider = pgm_read_word(&song[i + 1]);

    int noteDuration = (divider > 0) ? wholenote / divider : wholenote / 4;


    if (note > 0) {

      tone(buzzerPin, note, noteDuration);

    }

    delay(noteDuration * 1.3);

    noTone(buzzerPin);

  }


  noTone(buzzerPin); // make sure buzzer is off

}


void setup() {

  Serial.begin(9600);

}


void loop() {

  if (Serial.available() > 0) {

    keyPress = Serial.readStringUntil('\n');

    keyPress.trim();


    if (keyPress == "1") {

      playSong(marioTheme, marioLength, 200);

    } else if (keyPress == "2") {

      playSong(ngguuTheme, ngguuLength, 130);

    } else if (keyPress == "100") {

    } else if (keyPress == "3") {

      playSong(hpTheme, hpLength, 144);

    } else if (keyPress == "100") {

      noTone(buzzerPin); // stop immediately

    }

  }

}