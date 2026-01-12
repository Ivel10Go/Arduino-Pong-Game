#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MusicPlayer.h>

// Displaygröße
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define DISPLAY_RATE 24

// OLED-Objekt erstellen
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Schläger Variablen
#define PLAYER_HEIGHT 12
uint8_t pos1 = 22;
uint8_t pos2 = 22;

// Ball Variablen
#define INIT_BALL_RATE 12
float ballRate = INIT_BALL_RATE;
float ballPosX;
float ballPosY;
uint8_t ballDisX;
uint8_t ballDisY;
float ballDirX;
float ballDirY;

// Update Variablen
unsigned long time;  // aktuelle Zeit
unsigned long ballUpdate;  // Zeit für Ballberechnungen
unsigned long displayUpdate;  // Zeit für Display-Aktualisierung

// Score
uint8_t score1 = 0;
uint8_t score2 = 0;

// MusicPlayer
#define SPEAKER 9
MusicPlayer music(SPEAKER);


// Setup
void setup() {
    // Piepser initialisieren
    music.begin();

    //Buttons
    pinMode(5, INPUT);
    
    // Display initialisieren
    Wire.begin();
    Serial.begin(9600);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // I2C-Adresse meist 0x3C
        Serial.println(F("SSD1306 konnte nicht initialisiert werden!"));
        for (;;); // Stoppt Programm
    }
    
    display.clearDisplay(); // Bildschirm löschen
    display.display();
    
    // Ballberechnung & Displayaktualisierung initialisieren
    ballUpdate = millis();
    displayUpdate = millis();

    
    ballPosX = 64;
    ballPosY = 32;
    ballDirX = random(2) == 0 ? -1 : 1;
    ballDirY = random(2) == 0 ? -1 : 1;
    ballRate = INIT_BALL_RATE;
    
    // Intro starten
    intro();
    music.play();
}

// Main-Loop
void loop() {
    //Sound abspielen
    music.update();
    
    // Spieler berechnen
    calculatePlayers();
    
    time = millis();
    if(time > ballUpdate) {
        calculateBall();
        checkFail();
    }
    
    time = millis();
    if (time > displayUpdate) {
        draw();
    }

  
}

// Spielerberechnungen
void calculatePlayers() {
    // Spieler-Positionen auslesen
    pos1 = analogRead(0) / 23.25;
    pos2 = analogRead(1) / 23.25;
}

// Ballberechnungen
void calculateBall() {
    float new_x = ballPosX + ballDirX;
    float new_y = ballPosY + ballDirY;
    
    // Ball berührt Decke?
    if (new_y <= 1 || new_y >= 61) {
        ballDirY = -ballDirY; // Richtung umkehren
        ballDirY *= randomFloat(0.7, 1.2);
        //ballDirX *= randomFloat(0.8, 1.1);
        new_y += ballDirY + ballDirY;
        
    }
    
    // Ball berührt Spieler?
    if ((new_x == 3 && new_y > pos1 && new_y < pos1 + PLAYER_HEIGHT) || (new_x == 124 && new_y > pos2 && new_y < pos2 + PLAYER_HEIGHT)) {
        ballDirX = -ballDirX; // Richtung umkehren
        new_x += ballDirX + ballDirX;
        //tone(SPEAKER, 500, 100);
    }
    
    ballPosX = new_x;
    ballPosY = new_y;
    ballUpdate = millis() + ballRate;
    if (ballRate > 1.5) {
        ballRate -= 0.01;
        //music.tempo += 0.05;
    }
}

// Tests für Fehler eines Spielers
void checkFail() {
    if (ballPosX == 0) {
        score2++;
        reset();
        Serial.print("Spieler 2: ");
        Serial.println(score2);
        
    }
    if (ballPosX == 127) {
        score1++;
        reset();
        Serial.print("Spieler 1: ");
        Serial.println(score1);
    }
}

// Aktualisieren des Displays
void draw() {
    ballDisX = round(ballPosX);
    ballDisY = round(ballPosY);
    
    display.clearDisplay();// Bildschirm löschen

    //Court Zeichnen
    drawCourt();
    
    // Spieler zeichnen
    display.drawFastVLine(3, pos1, PLAYER_HEIGHT, SSD1306_WHITE);
    display.drawFastVLine(124, pos2, PLAYER_HEIGHT, SSD1306_WHITE);
    
    // Ball zeichnen
    //display.drawPixel(64, 32, SSD1306_WHITE);
    display.fillRect(ballPosX, ballPosY, 2, 2, SSD1306_WHITE);

    //Score
    drawScore1();
    drawScore2();
    
    display.display();  // Display aktualisieren
    
    displayUpdate = millis() + DISPLAY_RATE;
}

// Reset des Balls nach Punkt
void reset () {
    if (score1 > 5 || score2 > 5)  {
      ballPosX = 64;
      ballPosY = 32;
      ballDirX = random(2) == 0 ? -1 : 1;
      ballDirY = random(2) == 0 ? -1 : 1;
      ballRate = INIT_BALL_RATE;
      ballUpdate = millis() + 750;
      music.tempo = 144;
      score1 = 0;
      score2 = 0;
      intro();
    }
    
    ballPosX = 64;
    ballPosY = 32;
    ballDirX = random(2) == 0 ? -1 : 1;
    ballDirY = random(2) == 0 ? -1 : 1;
    ballRate = INIT_BALL_RATE;
    ballUpdate = millis() + 750;
    music.tempo = 144;
}

// Intro
void intro () {
    display.clearDisplay();  // Bildschirm löschen
    display.setTextSize(2);  // Textgröße (1–3 meist)
    display.setTextColor(SSD1306_WHITE);  // Weißer Text
    display.setCursor(10,10);  // Startposition (x, y)
    display.println("Pong-Game");
    display.setCursor(30,40);
    display.setTextSize(1);
    display.print("Hold START");
    display.display();
    
    while(digitalRead(5)==LOW){
      display.setCursor(10,10);
      display.setTextSize(2);// Startposition (x, y)
      display.println("Pong-Game");
      display.setCursor(30,40);
      display.setTextSize(1);
      display.print("Hold START");
      display.display();
      delay(500);
      display.clearDisplay();
      display.setCursor(10,10);
      display.setTextSize(2);// Startposition (x, y)
      display.println("Pong-Game");
      display.display();
      delay(500);
      }
}

float randomFloat (float min , float max) {
  float result;
  result = random(min * 100, max * 100) / 100.0;
  return result;
}

void drawCourt() {
  display.drawFastHLine(0, 0 ,128 ,SSD1306_WHITE);
  display.drawFastHLine(0, 63 ,128 ,SSD1306_WHITE);

  for (int y = 0; y < 64; y += 10) {
    display.drawFastVLine(64, y, 5, SSD1306_WHITE);
  }
}

void drawScore1() {
    display.setTextSize(1.5);  // Textgröße (1–3 meist)
    display.setTextColor(SSD1306_WHITE);  // Weißer Text
    display.setCursor(54,5);  // Startposition (x, y)
    display.println(score1);

}
void drawScore2() {
    display.setTextSize(1);  // Textgröße (1–3 meist)
    display.setTextColor(SSD1306_WHITE);  // Weißer Text
    display.setCursor(70,5);  // Startposition (x, y)
    display.println(score2);
}
