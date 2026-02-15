#include "../include/ball.h"

Ball::Ball(int radius, int displayWidth, int displayHeight) : radius(radius), displayWidth(displayWidth), displayHeight(displayHeight)
{
  speedX = START_SPEED_X;
  speedY = START_SPEED_Y;
  setDefaultPosition();
}

void Ball::update()
{
  if (x - radius <= 0 || x + radius >= displayWidth)
  {
    speedX *= -1;
  }

  if (y - radius <= 0 || y + radius >= displayHeight)
  {
    speedY *= -1;
  }

  x += speedX;
  y += speedY;
}

void Ball::setDefaultPosition()
{
  x = displayWidth / 2;
  y = displayHeight / 2;
}