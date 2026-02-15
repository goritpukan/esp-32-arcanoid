#define PLATFORM_SPEED 5
#define AI_PLATFORM_SPEED 1

#define PLATFORM_HEIGHT 20
#define PLATFORM_WIDTH 3

class Platform
{
private:
  int displayHeight;

public:
  int x;
  int y;
  Platform(int x, int displayHeight);
  void moveUp();
  void moveDown();
  void calculateMove(int ballX, int ballY);
  void setDefaultPosition();
};