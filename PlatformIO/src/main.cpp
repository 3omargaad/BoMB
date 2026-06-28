#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
// #include <avr/pgmspace.h>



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
const int visualizerPin = 6;

const int ledRedPin = 10;
const int ledYellowPin = 11;
const int ledGreenPin = 12;
const int ledBluePin = 13;

int selectedSong = 0;

const int songMin = 0;
const int songMax = 10;

String keyPress = "";


bool isPlaying = false;         // True while a song is actively playing.
bool isVisualizerOn = false;    // True when the LED visualizer should stay enabled.
bool stopSong = false;          // Set when playback should stop early.
bool debounce = false;          // Reserved for button debounce handling.

bool lastDownState = LOW;       // Previous reading for the down button.
bool lastUpState = LOW;         // Previous reading for the up button.
bool lastPlayState = LOW;       // Previous reading for the play button.
bool lastVisualizerState = LOW; // Previous reading for the visualizer button.

bool buttonPressedEvent(int pin, bool &lastState) {
  bool currentState = digitalRead(pin);
  bool pressed = (lastState == HIGH && currentState == LOW);
  lastState = currentState;
  return pressed;
}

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

void toggleLEDs(bool state) {
  isVisualizerOn = state;
  digitalWrite(ledRedPin, state);
  digitalWrite(ledYellowPin, state);
  digitalWrite(ledGreenPin, state);
  digitalWrite(ledBluePin, state);
}

// void visualiser() {
//   digitalWrite(ledRedPin, HIGH);
//   digitalWrite(ledYellowPin, HIGH);
//   digitalWrite(ledGreenPin, HIGH);
//   digitalWrite(ledBluePin, HIGH);
// }

void playSong(const uint16_t* song, int length, int tempo) {
  bool state = isVisualizerOn; // Store the current state of the visualizer
  digitalWrite(ledRedPin, LOW);
  digitalWrite(ledYellowPin, LOW);
  digitalWrite(ledGreenPin, LOW);
  digitalWrite(ledBluePin, LOW);

  int wholenote = (60000 * 4) / tempo;

  stopSong = false;
  bool localPlayState = LOW;


  for (int i = 0; i < length; i += 2) {


    if (buttonPressedEvent(visualizerPin, lastVisualizerState)) {
      toggleLEDs(!isVisualizerOn);
      state = isVisualizerOn; // Update the state variable to reflect the new visualizer state
    }

    if (buttonPressedEvent(playPin, localPlayState)) {
      Serial.println("Play button pressed during playback. Stopping song.");

      stopSong = true;
      noTone(buzzerPin);
      digitalWrite(ledRedPin, state);
      digitalWrite(ledYellowPin, state);
      digitalWrite(ledGreenPin, state);
      digitalWrite(ledBluePin, state);
      delay(100); // Debounce delay

      break;
    }


    int note = pgm_read_word(&song[i]);

    int divider = pgm_read_word(&song[i + 1]);

    int noteDuration = (divider > 0) ? wholenote / divider : wholenote / 4;


    if (note > 0) {

      tone(buzzerPin, note, noteDuration);
      
    }

    digitalWrite(ledRedPin, LOW);
    digitalWrite(ledYellowPin, LOW);
    digitalWrite(ledGreenPin, LOW);
    digitalWrite(ledBluePin, LOW);

    if (state) {
      if (note >= 31 && note <= 374) {
        digitalWrite(ledBluePin, HIGH);
      } else if (note >= 375 && note <= 524) {
        digitalWrite(ledGreenPin, HIGH);
      } else if (note >= 525 && note <= 699) {
        digitalWrite(ledYellowPin, HIGH);
      } else if (note >= 700 && note <= 5000) {
        digitalWrite(ledRedPin, HIGH);
      }
    }


    delay(noteDuration * 1.3);

    noTone(buzzerPin);
    digitalWrite(ledRedPin, LOW);
    digitalWrite(ledYellowPin, LOW);
    digitalWrite(ledGreenPin, LOW);
    digitalWrite(ledBluePin, LOW);
  }


  noTone(buzzerPin);
  toggleLEDs(state); // Turn off the visualizer when the song finishes.
}

void setup() {
  pinMode(downPin, INPUT);
  pinMode(upPin, INPUT);
  pinMode(playPin, INPUT);

  pinMode(ledRedPin, OUTPUT);
  pinMode(ledYellowPin, OUTPUT);
  pinMode(ledGreenPin, OUTPUT);
  pinMode(ledBluePin, OUTPUT);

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

  if (buttonPressedEvent(downPin, lastDownState)) {
    
    if (selectedSong == songMax) {
      selectedSong = songMin; // IF SELECTEDSONG EQUALS MAX SONG AMOUNT, SELECTEDSONG RESETS.
    } else if (selectedSong < songMax) {
      selectedSong++;
    }
    updateLCD(selectedSong);
    delay(350);

    Serial.println("Down button pressed. Selected song: " + songNames[selectedSong] + " (#" + String(selectedSong + 1) + ")");
  } // DOWN PIN SCROLL

  if (buttonPressedEvent(upPin, lastUpState)) {
    
    if (selectedSong == songMin) {
      selectedSong = songMax; // IF SELECTEDSONG EQUALS MAX SONG AMOUNT, SELECTEDSONG RESETS.
    } else if (selectedSong > songMin) {
      selectedSong--;
    }
    updateLCD(selectedSong);
    delay(350);
    Serial.println("Up button pressed. Selected song: " + songNames[selectedSong] + " (#" + String(selectedSong + 1) + ")");
  } // UP PIN SCROLL
  
  if (buttonPressedEvent(playPin, lastPlayState)) {
    playSong(songThemes[selectedSong], songsLengths[selectedSong], songsTempos[selectedSong]);
    delay(350);
    Serial.println("Play button pressed. Playing song: " + songNames[selectedSong] + " (#" + String(selectedSong + 1) + ")");
  } // PLAY PIN

  if (buttonPressedEvent(visualizerPin, lastVisualizerState)) {
    toggleLEDs(!isVisualizerOn);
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


