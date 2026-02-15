#include "../include/platform.h"

Platform::Platform(int x, int displayHeight) : x(x), displayHeight(displayHeight)
{
  setDefaultPosition();
}

void Platform::moveDown()
{
  if (y + PLATFORM_HEIGHT <= displayHeight)
  {
    y += PLATFORM_SPEED;
  }
}

void Platform::moveUp()
{
  if (y >= 0)
  {
    y -= PLATFORM_SPEED;
  }
}

void Platform::calculateMove(int ballX, int ballY)
{
  if (y <= ballY)
  {
    moveDown();
  }
  if (y + PLATFORM_HEIGHT >= ballY)
  {
    moveUp();
  }
}

void Platform::setDefaultPosition()
{
  y = (displayHeight / 2) + PLATFORM_HEIGHT / 2;
}