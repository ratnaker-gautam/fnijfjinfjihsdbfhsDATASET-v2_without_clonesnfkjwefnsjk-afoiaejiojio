//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SPEED 10
#define MAX_TURN_RATE 5

typedef struct {
  double x, y;
} point;

typedef struct {
  point position;
  double angle;
  double speed;
  double turnRate;
} car;

car createCar(double x, double y, double angle) {
  car c;
  c.position.x = x;
  c.position.y = y;
  c.angle = angle;
  c.speed = 0;
  c.turnRate = 0;
  return c;
}

void updateCar(car *c, double dt) {
  c->angle += c->turnRate * dt;
  c->speed += (c->turnRate / 10) * dt;
  if (c->speed > MAX_SPEED) {
    c->speed = MAX_SPEED;
  }
  if (c->speed < -MAX_SPEED) {
    c->speed = -MAX_SPEED;
  }
  c->position.x += c->speed * cos(c->angle) * dt;
  c->position.y += c->speed * sin(c->angle) * dt;
}

void drawCar(car *c) {
  printf("Car is at (%f, %f), angle %f, speed %f, turnRate %f\n", c->position.x, c->position.y, c->angle, c->speed, c->turnRate);
}

int main() {
  srand(time(NULL));
  car c = createCar(0, 0, 0);

  while (1) {
    double dt = 0.1;
    int action = rand() % 4;

    switch (action) {
      case 0:
        c.turnRate = -MAX_TURN_RATE;
        break;
      case 1:
        c.turnRate = MAX_TURN_RATE;
        break;
      case 2:
        c.speed = MAX_SPEED;
        break;
      case 3:
        c.speed = -MAX_SPEED;
        break;
    }

    updateCar(&c, dt);
    drawCar(&c);
  }

  return 0;
}