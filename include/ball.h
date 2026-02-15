#include <Adafruit_SSD1306.h>

#define START_SPEED_X 2
#define START_SPEED_Y 2

class Ball
{
private:
  int speedX;
  int speedY;
  int displayWidth;
  int displayHeight;

public:
  int x;
  int y;
  int radius;

  Ball(int radius, int displayWidth, int displayHeight);
  void update();
  void setDefaultPosition();
};