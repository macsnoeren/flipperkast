
#include <Wire.h>
#include "LiquidCrystal_I2C.h"

#define PACMAN_OPEN         0
#define PACMAN_CLOSE        1
#define PACMAN_OPEN_UP      2
#define PACMAN_OPEN_DOWN    3
#define PACMAN_CLOSE_UPDOWN 4
#define GHOST_NORMAL        5
#define GHOST_RIGHT         6
#define GHOST_LEFT          7


uint8_t pacman_open[8]  = { B00000, B01111, B11110, B11100, B11000, B11100, B11110, B01111 };
uint8_t pacman_close[8] = { B00000, B01110, B11111, B11111, B11111, B11111, B11111, B01110 };
uint8_t pacman_open_up[8] = { B00000, B10001, B11011, B11111, B11111, B01110, B00000, B00000 };
uint8_t pacman_open_down[8] = { B00000, B01110, B11111, B11111, B11011, B10001, B00000, B00000 };
uint8_t pacman_close_up_down[8] = { B00000, B01110, B11111, B11111, B11111, B01110, B00000, B00000 };
uint8_t ghost_normal[8] = { B00000, B01110, B11111, B10101, B11111, B11111, B11111, B10101 };
uint8_t ghost_right[8]  = { B00000, B01110, B11111, B11010, B11111, B11111, B11111, B01010 };
uint8_t ghost_left[8]   = { B00000, B01110, B11111, B01011, B11111, B11111, B11111, B01010 };

#define DISPLAY_ADDRESS 0x27
#define DISPLAY_WIDTH   20
#define DISPLAY_HEIGHT  4

LiquidCrystal_I2C lcd(DISPLAY_ADDRESS, DISPLAY_WIDTH, DISPLAY_HEIGHT);

void setup() {
  Serial.begin(9600);

  lcd.init();                      // initialize the lcd 
  lcd.backlight();

  lcd.createChar(PACMAN_OPEN, pacman_open);
  lcd.createChar(PACMAN_CLOSE, pacman_close);
  lcd.createChar(PACMAN_OPEN_UP, pacman_open_up);
  lcd.createChar(PACMAN_OPEN_DOWN, pacman_open_down);
  lcd.createChar(PACMAN_CLOSE_UPDOWN, pacman_close_up_down);
  lcd.createChar(GHOST_NORMAL, ghost_normal);
  lcd.createChar(GHOST_RIGHT, ghost_right);
  lcd.createChar(GHOST_LEFT, ghost_left);

  lcd.home();
  lcd.write(PACMAN_OPEN);
  lcd.write(PACMAN_CLOSE);
  lcd.write(GHOST_NORMAL);
  lcd.write(GHOST_RIGHT);
  lcd.write(GHOST_LEFT);

}

uint8_t printCharacterOnDisplay(uint8_t position, uint8_t symbol) {
  position = position % (DISPLAY_WIDTH*2 + (DISPLAY_HEIGHT-2)*2);

  if ( position < DISPLAY_WIDTH ) {
    lcd.setCursor(position, 0);
    lcd.write(symbol);
  
  } else if ( position < DISPLAY_WIDTH + 2 ) {
    uint8_t c = position - DISPLAY_WIDTH;
    lcd.setCursor(DISPLAY_WIDTH-1, c + 1);
    lcd.write(symbol);

  } else if ( position < DISPLAY_WIDTH + 2 + DISPLAY_WIDTH ) {
    lcd.setCursor(DISPLAY_WIDTH-(position-DISPLAY_WIDTH-2 + 1), 3);
    lcd.write(symbol);
  
  } else if ( position < DISPLAY_WIDTH + 2 + DISPLAY_WIDTH + 2 ) {
    uint8_t c = position - DISPLAY_WIDTH - 2 - DISPLAY_WIDTH;
    Serial.println("----");
    Serial.println(c);
    Serial.println(DISPLAY_WIDTH - 1 - c);
    lcd.setCursor(0, DISPLAY_HEIGHT - 2 - c);
    lcd.write(symbol);
  }

  return position;
}

void clearRound() {
  lcd.setCursor(0, 0);
  for ( int i=0; i < DISPLAY_WIDTH; i++ ) {
    lcd.write((uint8_t) ' ');
  }
  lcd.setCursor(0, 3);
  for ( int i=0; i < DISPLAY_WIDTH; i++ ) {
    lcd.write((uint8_t) ' ');
  }

  for ( int i=0; i < DISPLAY_HEIGHT-2; i++ ) {
    lcd.setCursor(0, i+1);
    lcd.write((uint8_t) ' ');
    lcd.setCursor(DISPLAY_WIDTH-1, i+1);
    lcd.write((uint8_t) ' ');
  }
}

void animationLoop( uint16_t ts ) {
  uint8_t tick = ts / 400; // seconds tick
  static uint8_t tick_last = 0;
  static uint8_t positionPacman = 0;
  static uint8_t positionGhost1 = 20;
  static uint8_t positionGhost2 = 25;
  static uint8_t positionGhost3 = 15;

  if ( tick != tick_last ) {
    // Clear the screen
    printCharacterOnDisplay(positionPacman, ' ');
    printCharacterOnDisplay(positionGhost1, ' ');
    printCharacterOnDisplay(positionGhost2, ' ');
    printCharacterOnDisplay(positionGhost3, ' ');

    if ( tick % 2 ) { // PACMAN
      positionPacman = printCharacterOnDisplay(positionPacman+1, PACMAN_OPEN);
    } else {
      positionPacman = printCharacterOnDisplay(positionPacman+1, PACMAN_CLOSE);
    }

    switch ( tick % 4 ) { // GHOSTS
      case 0:
        positionGhost1 = printCharacterOnDisplay(positionGhost1+1, GHOST_NORMAL);
        positionGhost2 = printCharacterOnDisplay(positionGhost2+1, GHOST_NORMAL);
        positionGhost3 = printCharacterOnDisplay(positionGhost3+1, GHOST_NORMAL);
        break;
      case 1:
        positionGhost1 = printCharacterOnDisplay(positionGhost1+1, GHOST_RIGHT);
        positionGhost2 = printCharacterOnDisplay(positionGhost2+1, GHOST_RIGHT);
        positionGhost3 = printCharacterOnDisplay(positionGhost3+1, GHOST_RIGHT);
        break;
      case 2:
        positionGhost1 = printCharacterOnDisplay(positionGhost1+1, GHOST_NORMAL);
        positionGhost2 = printCharacterOnDisplay(positionGhost2+1, GHOST_NORMAL);
        positionGhost3 = printCharacterOnDisplay(positionGhost3+1, GHOST_NORMAL);
        break;
      case 3:
        positionGhost1 = printCharacterOnDisplay(positionGhost1+1, GHOST_LEFT);
        positionGhost2 = printCharacterOnDisplay(positionGhost2+1, GHOST_LEFT);
        positionGhost3 = printCharacterOnDisplay(positionGhost3+1, GHOST_LEFT);
        break;
    }    

    tick_last = tick;
  }

}

void loop() {
  animationLoop(millis());
}
