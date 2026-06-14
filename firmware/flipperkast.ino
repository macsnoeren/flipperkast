// Firmware for the Flipperkast build for ESPS32S2 (LOLIN S2 mini) by Noortje and Maurice
// Board: ESP32 => LOLIN S2 Mini

#include "Wire.h" // In standard library
#include "ESP32Servo.h" // by Kevin Harrington and John K. Bernett - https://madhephaestus.github.io/ESP32Servo/annotated.html
#include "LiquidCrystal_I2C.h" // by Frank de Brabander - https://github.com/johnrickman/LiquidCrystal_I2C

#define SERVO_1_PIN 39
#define SERVO_2_PIN 40
#define SERVO_3_PIN 38

#define SENSOR_1_PIN 14
#define SENSOR_2_PIN 13
#define SENSOR_3_PIN 12
#define SENSOR_4_PIN 9
#define SENSOR_5_PIN 10
#define SENSOR_ACTIVE_DELAY 1000

#define SOLENOID_1_PIN 2 // --enige die we gebruiken
#define SOLENOID_2_PIN 3
#define SOLENOID_ACTIVE_DELAY 500

#define MOTOR_1_PIN 4 // --altijd aan

#define SDA_PIN 18
#define SCL_PIN 21

#define MAX_LIVES 3

#define HEART 1
#define PACMAN 2
#define GHOST 3

uint8_t ghost[8]   = {0x00, 0x0e, 0x1f, 0x15, 0x1f, 0x1f, 0x15, 0x00};
uint8_t heart[8]   = {0x0, 0xa, 0x1f, 0x1f, 0xe, 0x4, 0x0};
uint8_t pacman[8]  = {0x0F, 0x1E, 0x1C, 0x18, 0x1C, 0x1E, 0x0F, 0x00};

#define STUK     4
#define STUKTWEE 5
#define STUKDRIE 6

uint8_t stuk[8]     = {0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f};
uint8_t stuktwee[8] = {0x00, 0x00, 0x00, 0x00, 0x1f, 0x1f, 0x1f, 0x1f};
uint8_t stukdrie[8] = {0x1f, 0x1f, 0x1f, 0x1f, 0x00, 0x00, 0x00, 0x00};

// Globale variabelen servo's
Servo servo_1;
Servo servo_2;
Servo servo_3;

LiquidCrystal_I2C lcd(0x27, 20, 4);

unsigned long score = 0;
unsigned long highscore = 0;
unsigned int lives = MAX_LIVES;

unsigned long display_ts = 0;
void updateDisplay() {
  if ( millis() > display_ts + 1000 ) {
    lcd.setCursor(6, 2);
    lcd.print("Score:              ");
    lcd.setCursor(13, 2);
    lcd.print(score);    
    lcd.setCursor(0, 0);
    lcd.print("highscore:              ");
    lcd.setCursor(11, 0);
    lcd.print(highscore);

    // Display total lives with ghosts
    lcd.setCursor(16,3);
    lcd.print("   ");
    if ( lives > 0 && lives <= MAX_LIVES ) {
      lcd.setCursor(16,3);
      for ( int i = 0; i < lives; i++ ) {
        lcd.write(GHOST);
      }
    }
    display_ts = millis();
  }
}

void setup() {
  Serial.begin(9600);
  Serial.println("PACMAN!!");

  pinMode(SOLENOID_1_PIN, OUTPUT);
  pinMode(SOLENOID_2_PIN, OUTPUT);
  pinMode(MOTOR_1_PIN, OUTPUT);
  digitalWrite (MOTOR_1_PIN, HIGH);

  pinMode(SENSOR_1_PIN, INPUT_PULLUP);
  pinMode(SENSOR_2_PIN, INPUT_PULLUP);
  pinMode(SENSOR_3_PIN, INPUT_PULLUP);
  pinMode(SENSOR_4_PIN, INPUT_PULLUP);
  pinMode(SENSOR_5_PIN, INPUT_PULLUP);

  servo_1.attach(SERVO_1_PIN);
  servo_2.attach(SERVO_2_PIN);
  servo_3.attach(SERVO_3_PIN);

  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.createChar(1, heart);
  lcd.createChar(2, pacman);
  lcd.createChar(3, ghost);
  lcd.createChar(4, stuk);
  lcd.createChar(5, stuktwee);
  lcd.createChar(6, stukdrie);
  lcd.home();
  lcd.backlight();
  lcd.clear();
  delay(100);

  updateDisplay();
}

void playerLost () {
  Serial.println("playerLost!");
  if ( score > 0 ) {
    if ( score > highscore ) {
      highscore = score;
      for ( int i = 0; i < 5; i++ ) {
        lcd.clear();
        delay(1000);
        lcd.setCursor(0, 1);
        lcd.print("!!!NEW HIGHSCORE!!!!");
        delay(1000);
      }
    } else {
      for ( int i = 0; i < 5; i++ ) {
        lcd.clear();
        delay(1000);
        lcd.setCursor(0, 1);
        lcd.print("!!!    LOSER    !!!!");
        delay(1000);
      }
    }
  } else {
    for ( int i = 0; i < 5; i++ ) {
      lcd.clear();
      delay(1000);
      lcd.setCursor(0, 1);
      lcd.print("!!! ULTRA LOSER !!!!");
      delay(1000);
    }
  }

  // Reset
  lcd.clear();
  lives = 3;
  score = 0;
}

/////////////////////////////////////////////////////////////////////
// SOLENOID HANDLING                                               //
/////////////////////////////////////////////////////////////////////
unsigned long solenoid_1_ts = 0;
bool solenoid_1_active = false;
void activateSolenoid1() { // Use to activate solenoid, main function handles deactivation
  if ( !solenoid_1_active ) {
    Serial.println("Solenoid 1 Actief!");
    digitalWrite(SOLENOID_1_PIN, HIGH);
    solenoid_1_active = true;
    solenoid_1_ts = millis();
  }
}

void handleSolenoid1() { // Call in loop function to check when to deactivate
  if ( solenoid_1_active && millis() > solenoid_1_ts + SOLENOID_ACTIVE_DELAY ) {
    Serial.println("Solenoid 1 Klaar!");
    digitalWrite(SOLENOID_1_PIN, LOW);
    solenoid_1_active = false;
  }
}

/////////////////////////////////////////////////////////////////////
// SENSOR HANDLING                                                 //
/////////////////////////////////////////////////////////////////////

//sensoor 1, solonoid.
unsigned long sensor_1_ts = 0;
bool sensor_1_active = false;
void handleSensor1() {
  if ( digitalRead(SENSOR_1_PIN) == LOW && !sensor_1_active ) {
    Serial.println("Sensor 1 Actief!");
    activateSolenoid1();
    score += 500;
    sensor_1_active = true;
    sensor_1_ts = millis();
  }

  if ( sensor_1_active && millis() > sensor_1_ts + SENSOR_ACTIVE_DELAY ) {
    sensor_1_active = false;
  }
}

//sensoor 2, : ben je af
unsigned long sensor_2_ts = 0;
bool sensor_2_active = false;
void handleSensor2() {
  if ( digitalRead(SENSOR_2_PIN) == LOW && !sensor_2_active ) {
    Serial.println("Sensor 2 Actief!");
    lives = lives - 1;
    if ( lives <= 0 ) {
      playerLost();
    }
    //score += 200;
    sensor_2_active = true;
    sensor_2_ts = millis();
  }

  if ( sensor_2_active && millis() > sensor_2_ts + SENSOR_ACTIVE_DELAY ) {
    sensor_2_active = false;
  }
}

//sensoor 3, . roterende poort.
unsigned long sensor_3_ts = 0;
bool sensor_3_active = false;
void handleSensor3() {
  if ( digitalRead(SENSOR_3_PIN) == LOW && !sensor_3_active ) {
    Serial.println("Sensor 3 Actief!");
    score += 400;
    sensor_3_active = true;
    sensor_3_ts = millis();
  }

  if ( sensor_3_active && millis() > sensor_3_ts + SENSOR_ACTIVE_DELAY ) {
    sensor_3_active = false;
  }
}

//sensoor 4, . boven
unsigned long sensor_4_ts = 0;
bool sensor_4_active = false;
void handleSensor4() {
  if ( digitalRead(SENSOR_4_PIN) == LOW && !sensor_4_active ) {
    Serial.println("Sensor 4 Actief!");
    score += 200;
    sensor_4_active = true;
    sensor_4_ts = millis();
  }

  if ( sensor_4_active && millis() > sensor_4_ts + SENSOR_ACTIVE_DELAY ) {
    sensor_4_active = false;
  }
}
//secret
unsigned long sensor_5_ts = 0;
bool sensor_5_active = false;
void handleSensor5() {
  if ( digitalRead(SENSOR_5_PIN) == LOW && !sensor_5_active ) {
    Serial.println("Sensor 5 Actief!");
    score += 670;
    sensor_5_active = true;
    sensor_5_ts = millis();
  }

  if ( sensor_5_active && millis() > sensor_5_ts + SENSOR_ACTIVE_DELAY ) {
    sensor_5_active = false;
  }
}


unsigned long servo_ts = 0;
unsigned int servoStep = 0;
void handleServos() {
    if ( millis() > servo_ts + 1000) {
        servoStep = (servoStep + 1) % 2;
        servo_ts = millis();
    }

    if (servoStep == 0) {
        //Serial.println ("servo 0");
        servo_1.write(0);
        servo_2.write(0);
        servo_3.write(0);
   
    } else {
        //Serial.println ("servo 1000");
        servo_1.write(180);
        servo_2.write(180);
        servo_3.write(180);
    }
}



void loop() {

  handleSolenoid1();
  
  handleSensor1();
  handleSensor2();
  handleSensor3();
  handleSensor4();
  handleSensor5();

  handleServos();

  updateDisplay();

  delay(50);
}
