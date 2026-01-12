#include "Arduino.h"
#include "MusicPlayer.h"

const int MusicPlayer::_melody[] PROGMEM = {
  // INDIA
  NOTE_C4,8, NOTE_D4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,4,
  NOTE_D4,8, NOTE_E4,8, NOTE_F4,8, REST,8,
  NOTE_E4,8, NOTE_E4,8, NOTE_D4,8, NOTE_D4,8, NOTE_D4,8, NOTE_B4,8, NOTE_D4,8, NOTE_C4,4,

  NOTE_C4,8, NOTE_C4,8, NOTE_G4,8, NOTE_G4,8, NOTE_G4,8, NOTE_G4,8, NOTE_G4,8, NOTE_G4,4,
  NOTE_A4,8, NOTE_F4,8, REST,8,

  NOTE_F4,8, NOTE_F4,8, NOTE_F4,8, NOTE_F4,8, NOTE_E4,8, NOTE_D4,8, NOTE_D4,8, NOTE_F4,4,
  NOTE_E4,8, NOTE_E4,8, NOTE_D4,8, NOTE_E4,8, NOTE_G4,8, NOTE_G4,4,
  NOTE_A4,8, NOTE_F4,8, NOTE_F4,4,

  NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_E4,8, NOTE_D4,8, NOTE_B4,8, NOTE_D4,4,
  NOTE_C4,4,

  // PACMAN
  // Score available at https://musescore.com/user/85429/scores/107109
  NOTE_B4, 16, NOTE_B5, 16, NOTE_FS5, 16, NOTE_DS5, 16, //1
  NOTE_B5, 32, NOTE_FS5, -16, NOTE_DS5, 8, NOTE_C5, 16,
  NOTE_C6, 16, NOTE_G6, 16, NOTE_E6, 16, NOTE_C6, 32, NOTE_G6, -16, NOTE_E6, 8,

  NOTE_B4, 16,  NOTE_B5, 16,  NOTE_FS5, 16,   NOTE_DS5, 16,  NOTE_B5, 32,  //2
  NOTE_FS5, -16, NOTE_DS5, 8,  NOTE_DS5, 32, NOTE_E5, 32,  NOTE_F5, 32,
  NOTE_F5, 32,  NOTE_FS5, 32,  NOTE_G5, 32,  NOTE_G5, 32, NOTE_GS5, 32,  NOTE_A5, 16, NOTE_B5, 8,
  // LOOP PACMAN
  NOTE_B4, 16, NOTE_B5, 16, NOTE_FS5, 16, NOTE_DS5, 16, //1
  NOTE_B5, 32, NOTE_FS5, -16, NOTE_DS5, 8, NOTE_C5, 16,
  NOTE_C6, 16, NOTE_G6, 16, NOTE_E6, 16, NOTE_C6, 32, NOTE_G6, -16, NOTE_E6, 8,

  NOTE_B4, 16,  NOTE_B5, 16,  NOTE_FS5, 16,   NOTE_DS5, 16,  NOTE_B5, 32,  //2
  NOTE_FS5, -16, NOTE_DS5, 8,  NOTE_DS5, 32, NOTE_E5, 32,  NOTE_F5, 32,
  NOTE_F5, 32,  NOTE_FS5, 32,  NOTE_G5, 32,  NOTE_G5, 32, NOTE_GS5, 32,  NOTE_A5, 16, NOTE_B5, 8,

  // TETRIS
  //Based on the arrangement at https://www.flutetunes.com/tunes.php?id=192

  NOTE_E5, 4,  NOTE_B4, 8,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_C5, 8,  NOTE_B4, 8,
  NOTE_A4, 4,  NOTE_A4, 8,  NOTE_C5, 8,  NOTE_E5, 4,  NOTE_D5, 8,  NOTE_C5, 8,
  NOTE_B4, -4,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_E5, 4,
  NOTE_C5, 4,  NOTE_A4, 4,  NOTE_A4, 4, REST, 4,
  //40

  REST, 8, NOTE_D5, 4,  NOTE_F5, 8,  NOTE_A5, 4,  NOTE_G5, 8,  NOTE_F5, 8,
  NOTE_E5, -4,  NOTE_C5, 8,  NOTE_E5, 4,  NOTE_D5, 8,  NOTE_C5, 8,
  NOTE_B4, 4,  NOTE_B4, 8,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_E5, 4,
  NOTE_C5, 4,  NOTE_A4, 4,  NOTE_A4, 4, REST, 4,
  //40

  NOTE_E5, 2, NOTE_C5, 2,
  NOTE_D5, 2, NOTE_B4, 2,
  NOTE_C5, 2, NOTE_A4, 2,
  NOTE_B4, 1,
  //14

  NOTE_E5, 2, NOTE_C5, 2,
  NOTE_D5, 2, NOTE_B4, 2,
  NOTE_C5, 4, NOTE_E5, 4, NOTE_A5, 2,
  NOTE_GS5, 1,
  //16

  NOTE_E5, 4,  NOTE_B4, 8,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_C5, 8,  NOTE_B4, 8,
  NOTE_A4, 4,  NOTE_A4, 8,  NOTE_C5, 8,  NOTE_E5, 4,  NOTE_D5, 8,  NOTE_C5, 8,
  NOTE_B4, -4,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_E5, 4,
  NOTE_C5, 4,  NOTE_A4, 4,  NOTE_A4, 4, REST, 4,
  //40

  REST, 8, NOTE_D5, 4,  NOTE_F5, 8,  NOTE_A5, 4,  NOTE_G5, 8,  NOTE_F5, 8,
  REST, 8, NOTE_E5, 4,  NOTE_C5, 8,  NOTE_E5, 4,  NOTE_D5, 8,  NOTE_C5, 8,
  REST, 8, NOTE_B4, 4,  NOTE_C5, 8,  NOTE_D5, 4,  NOTE_E5, 4,
  REST, 8, NOTE_C5, 4,  NOTE_A4, 8,  NOTE_A4, 4, REST, 4,
  //44
};


const int MusicPlayer::_notes = sizeof(_melody) / sizeof(_melody[0]) / 2;

MusicPlayer::MusicPlayer(int pin) {
  _pin = pin;
}

void MusicPlayer::begin() {
  pinMode(_pin, OUTPUT);
}

void MusicPlayer::play() {
  _isPlaying = true;
}

void MusicPlayer::stop() {
  _isPlaying = false;
}

void MusicPlayer::update() {
  if (_isPlaying) {
    if ((millis() - _noteStart) > (unsigned long)_noteDuration) {
      noTone(_pin);
      _wholenote = (60000 * 4) / tempo;

      // calculates the duration of each note
      _divider = pgm_read_word(&_melody[_currentNote + 1]);
      if (_divider > 0) {
        // regular note, just proceed
        _noteDuration = (_wholenote) / _divider;
      } else if (_divider < 0) {
        // dotted notes are represented with negative durations!!
        _noteDuration = (_wholenote) / abs(_divider);
        _noteDuration *= 1.5; // increases the duration in half for dotted notes
      }

      // we only play the note for 90% of the duration, leaving 10% as a pause
      tone(_pin, pgm_read_word(&_melody[_currentNote]), _noteDuration * 0.9);
      _noteStart = millis();

      _currentNote += 2;
      if (!(_currentNote < _notes * 2)) {
        _currentNote = 0;
      }
      Serial.print("Next note: ");
      Serial.print(_currentNote);
      Serial.print("  pitch: ");
      Serial.println(pgm_read_word(&_melody[_currentNote]));
    }
  }
}
