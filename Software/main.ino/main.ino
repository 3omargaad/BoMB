#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);

// LiquidCrystal_I2C lcd(0x27, 16, 2); // 16x2 LCD

#include "mario.h"

#include "ngguu.h"

#include "hp.h"


const int downPin = 12;
const int upPin = 13;
const int playPin = 8;
const int pausePin = 7;
const int buzzerPin = 2;

int selectedSong = 0;

const int songMin = 0;
const int songMax = 2;

String keyPress = "";


bool isPlaying = false;
bool stopSong = false;
bool debounce = false;

unsigned long lastNoteTime = 0;
int currentNoteIndex = 0;



void playSong(const uint16_t* song, int length, int tempo) {

  int wholenote = (60000 * 4) / tempo;

  stopSong = false;


  for (int i = 0; i < length; i += 2) {

    // Check for "100" to stop song

    if (Serial.available() > 0) {

      String input = Serial.readStringUntil('\n');

      input.trim();

      if (digitalRead(pausePin) == HIGH) {

        stopSong = true;
        noTone(buzzerPin);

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
  pinMode(downPin, INPUT_PULLUP);
  pinMode(upPin, INPUT_PULLUP);
  pinMode(playPin, INPUT_PULLUP);

  lcd.begin(16, 2);
  lcd.backlight();

  Serial.begin(9600);

  updateLCD(selectedSong);

}


void loop() {

  if (digitalRead(playPin) == HIGH && isPlaying == false) {
    playSong(marioTheme, marioLength, marioTempo);
    isPlaying = true;
    currentNoteIndex = 0;
    lastNoteTime = millis();
  }
  
  if(digitalRead(pausePin) == HIGH && isPlaying == true) {
    noTone(buzzerPin);
    isPlaying = false;
    currentNoteIndex = 0;
  }

  if (isPlaying && millis() - lastNoteTime >= marioTempo) {
    if (currentNoteIndex < marioLength) {
      tone(buzzerPin, marioTheme[currentNoteIndex]);
      lastNoteTime = millis();
      currentNoteIndex++;
    } else {
      noTone(buzzerPin);   // End of song
      isPlaying = false;
    }
  }

  if (digitalRead(downPin) == HIGH && selectedSong < songMax) {
    selectedSong++;
    updateLCD(selectedSong);
    delay(350); // simple debounce
  }

  if (digitalRead(upPin) == HIGH && selectedSong > songMin) {
    selectedSong--;
    updateLCD(selectedSong);
    delay(350); // simple debounce
  }

  // if (digitalRead(pausePin) == HIGH) {
  //   noTone(buzzerPin);
  // }

  Serial.println(isPlaying);

  if (Serial.available() > 0) {

    keyPress = Serial.readStringUntil('\n');

    keyPress.trim();

    Serial.println(keyPress);

    switch (keyPress.toInt()) {
      case 1:
        playSong(marioTheme, marioLength, marioTempo);
        break;

      case 2:
        playSong(ngguuTheme, ngguuLength, ngguuTempo);
        break;

      case 3:
        playSong(hpTheme, hpLength, hpTempo);
        break;
    }


    // if (keyPress == "1") {

    //   playSong(marioTheme, marioLength, marioTempo);

    // } 
    // else if (keyPress == "2") {

    //   playSong(ngguuTheme, ngguuLength, ngguuTempo);

    // } else if (keyPress == "3") {

    //   playSong(hpTheme, hpLength, hpTempo);

    // } else if (keyPress == "100") {

    //   noTone(buzzerPin); // stop immediately

    // }

  }

}

void updateLCD(int selectedSong) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Song #" + String(selectedSong + 1));
  lcd.setCursor(0, 1);

  switch (selectedSong) {
    case 0:
      lcd.print("NEVER GONNA GIVE");
      break;
    case 1:
      lcd.print("IMPERIAL MARCH");
      break;
    case 2:
      lcd.print("USSR ANTHEM");
      break;
  }

  Serial.print("Option ");
  Serial.println(selectedSong);
}
