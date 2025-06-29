#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <avr/pgmspace.h>



LiquidCrystal_I2C lcd(0x27, 16, 2); // 16x2 LCD

#include "mario.h"
#include "ngguu.h"
#include "hp.h"
#include "tetris.h"
#include "im.h"
#include "nokia.h"
#include "sonic.h"
#include "pinkpan.h"
#include "pacman.h"
#include "mii.h"
#include "lion.h"

// Song Files C modules


const int buzzerPin = 2;
const int downPin = 3;
const int upPin = 4;
const int playPin = 5;
//const int ledVisualPin = 6;

int selectedSong = 0;

const int songMin = 0;
const int songMax = 10;

String keyPress = "";


bool isPlaying = false;
bool stopSong = false;
bool debounce = false;

const String songNames[songMax + 1] = {
  "Super Mario Bros ",
  "Rickroll        ",
  "Harry Potter    ",
  "Tetris          ",
  "Imperial March  ",
  "Nokia Ringtone  ",
  "Sonic           ",
  "Pink Panther    ",
  "Pacman          ",
  "Mii Channel     ",
  "The Lions Sleeps",
};

const uint16_t* songThemes[songMax + 1] = {
  marioTheme,
  ngguuTheme,
  hpTheme,
  tetrisTheme,
  imTheme,
  nokiaTheme,
  sonicTheme,
  pinkpanTheme,
  pacmanTheme,
  miiTheme,
  lionTheme,
};

const int songsTempos[songMax + 1] = {
  marioTempo,
  ngguuTempo,
  hpTempo,
  tetrisTempo,
  imTempo,
  nokiaTempo,
  sonicTempo,
  pinkpanTempo,
  pacmanTempo,
  miiTempo,
  lionTempo,
};


const int songsLengths[songMax + 1] = {
  marioLength,
  ngguuLength,
  hpLength,
  tetrisLength,
  imLength,
  nokiaLength,
  sonicLength,
  pinkpanLength,
  pacmanLength,
  miiLength,
  lionLength,
};

unsigned long lastNoteTime = 0;
int currentNoteIndex = 0;

void updateLCD(int selectedSong) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Song #" + String(selectedSong + 1));
  lcd.setCursor(0, 1);
  lcd.print(songNames[selectedSong]);
  // switch (selectedSong) {
  //   case 0:
  //     lcd.print("Super Mario Bros");
  //     break;
  //   case 1:
  //     lcd.print("Never Gonna Give");
  //     break;
  //   case 2:
  //     lcd.print("Harry Potter    ");
  //     break;
  //   case 3:
  //     lcd.print("Tetris          ");
  //     break;
  //   case 4:
  //     lcd.print("Imperial March  ");
  //     break;
  //   case 5:
  //     lcd.print("Fur Elise       ");
  //     break;
  //   case 6:
  //     lcd.print("Nokia Ringtone  ");
  //     break;
  // }

  Serial.print("Option ");
  Serial.println(selectedSong);
}

void playSong(const uint16_t* song, int length, int tempo) {

  int wholenote = (60000 * 4) / tempo;

  stopSong = false;


  for (int i = 0; i < length; i += 2) {

    if (Serial.available() > 0) {

      String input = Serial.readStringUntil('\n');

      input.trim();

      if (digitalRead(playPin) == HIGH) {

        stopSong = true;
        noTone(buzzerPin);
        delay(100); // Debounce delay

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


  noTone(buzzerPin);

}


void setup() {
  pinMode(downPin, INPUT_PULLUP);
  pinMode(upPin, INPUT_PULLUP);
  pinMode(playPin, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600);

  updateLCD(selectedSong);

}


void loop() {

  // if (digitalRead(playPin) == HIGH && isPlaying == false) {
  //   playSong(marioTheme, marioLength, marioTempo);
  //   isPlaying = true;
  //   currentNoteIndex = 0;
  //   lastNoteTime = millis();
  // }
  
  // if(digitalRead(pausePin) == HIGH && isPlaying == true) {
  //   noTone(buzzerPin);
  //   isPlaying = false;
  //   currentNoteIndex = 0;
  // }

  // if (isPlaying && millis() - lastNoteTime >= marioTempo) {
  //   if (currentNoteIndex < marioLength) {
  //     tone(buzzerPin, marioTheme[currentNoteIndex]);
  //     lastNoteTime = millis();
  //     currentNoteIndex++;
  //   } else {
  //     noTone(buzzerPin);
  //     isPlaying = false;
  //   }
  // }

  if (digitalRead(downPin) == HIGH) {
    
    if (selectedSong == songMax) {
      selectedSong = songMin; // IF SELECTEDSONG EQUALS MAX SONG AMOUNT, SELECTEDSONG RESETS.
    } else if (selectedSong < songMax) {
      selectedSong++;
    }
    updateLCD(selectedSong);
    delay(350);
  } // DOWN PIN SCROLL

  if (digitalRead(upPin) == HIGH) {
    
    if (selectedSong == songMin) {
      selectedSong = songMax; // IF SELECTEDSONG EQUALS MAX SONG AMOUNT, SELECTEDSONG RESETS.
    } else if (selectedSong > songMin) {
      selectedSong--;
    }
    updateLCD(selectedSong);
    delay(350);
  } // DOWN PIN SCROLL
  
  if (digitalRead(playPin) == HIGH) {
    playSong(songThemes[selectedSong], songsLengths[selectedSong], songsTempos[selectedSong]);
    delay(350);
  } // DOWN PIN SCROLL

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
  }
}  

// }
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


