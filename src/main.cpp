#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>
#include "../include/ball.h"
#include "../include/platform.h"

// Display config
#define SCREEN_ADDR 0x3C
#define DISPLAY_WIDTH 128
#define DISPLAY_HEIGHT 64

// Button config
#define LEFT_BUTTON_PIN 33
#define RIGHT_BUTTON_PIN 25

Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire, -1);

Preferences preferences;

Ball ball(2, DISPLAY_WIDTH, DISPLAY_HEIGHT);

Platform platformLeft(0, DISPLAY_HEIGHT);
Platform platformRight(DISPLAY_WIDTH - PLATFORM_WIDTH, DISPLAY_HEIGHT);

int score = 0;
int highscore = 0;

void setDefaultPosition();
void printCenteredText(Adafruit_SSD1306 &display, int y, String text, int textSize = 1);

void setup()
{
  Serial.begin(115200);
  delay(250);

  preferences.begin("arcanoid", false);

  highscore = preferences.getInt("highscore", 0);

  pinMode(LEFT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(RIGHT_BUTTON_PIN, INPUT_PULLUP);

  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR))
  {
    Serial.println("SSD1306 allocation failed");
    for (;;)
      ;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("Arcanoid");
  display.display();
  delay(1000);
}

void loop()
{
  display.clearDisplay();

  printCenteredText(display, 10, String(score), 2);

  ball.update();
  display.drawCircle(ball.x, ball.y, ball.radius, 1);

  if (digitalRead(LEFT_BUTTON_PIN) == LOW)
  {
    platformLeft.moveDown();
  }
  if (digitalRead(RIGHT_BUTTON_PIN) == LOW)
  {
    platformLeft.moveUp();
  }
  display.drawRect(platformLeft.x, platformLeft.y, PLATFORM_WIDTH, PLATFORM_HEIGHT, 1);

  platformRight.calculateMove(ball.x, ball.y);
  display.drawRect(platformRight.x, platformRight.y, PLATFORM_WIDTH, PLATFORM_HEIGHT, 1);

  // Handle player game over
  if (ball.x - ball.radius <= 0 && (ball.y + ball.radius < platformLeft.y || ball.y - ball.radius > platformLeft.y + PLATFORM_HEIGHT))
  {
    display.clearDisplay();
    display.setTextSize(1);
    printCenteredText(display, 20, "Game over", 1);
    if (score > highscore)
    {
      preferences.putInt("highscore", score);
      printCenteredText(display, 30, "New highscore: ", 1);
    }
    printCenteredText(display, 40, "highscore: " + String(highscore), 1);
    display.display();
    setDefaultPosition();
    delay(3000);
  }

  // Handle bot game over
  if (ball.x + ball.radius >= DISPLAY_WIDTH && ((ball.y + ball.radius < platformRight.y || ball.y - ball.radius > platformRight.y + PLATFORM_HEIGHT)))
  {
    score++;
    setDefaultPosition();
    delay(500);
  }

  display.display();
  delay(5);
}

void setDefaultPosition()
{
  ball.setDefaultPosition();
  platformLeft.setDefaultPosition();
  platformRight.setDefaultPosition();
}

void printCenteredText(Adafruit_SSD1306 &display, int y, String text, int textSize)
{
  int16_t x1, y1;
  uint16_t w, h;

  display.setTextSize(textSize);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int cursorX = (display.width() - w) / 2;
  display.setCursor(cursorX, y);
  display.print(text);
}