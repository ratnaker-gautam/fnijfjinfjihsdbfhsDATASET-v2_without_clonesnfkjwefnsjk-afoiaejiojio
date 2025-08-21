//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x;
  double y;
} Vector2D;

typedef struct {
  double angle;
  double speed;
} Motion;

Vector2D vector2D(double x, double y) {
  Vector2D v;
  v.x = x;
  v.y = y;
  return v;
}

Motion motion(double angle, double speed) {
  Motion m;
  m.angle = angle;
  m.speed = speed;
  return m;
}

Vector2D addVector2D(Vector2D a, Vector2D b) {
  Vector2D c;
  c.x = a.x + b.x;
  c.y = a.y + b.y;
  return c;
}

Vector2D subtractVector2D(Vector2D a, Vector2D b) {
  Vector2D c;
  c.x = a.x - b.x;
  c.y = a.y - b.y;
  return c;
}

double dotProductVector2D(Vector2D a, Vector2D b) {
  return a.x * b.x + a.y * b.y;
}

double magnitudeVector2D(Vector2D v) {
  return sqrt(v.x * v.x + v.y * v.y);
}

Vector2D normalizeVector2D(Vector2D v) {
  double magnitude = magnitudeVector2D(v);
  v.x /= magnitude;
  v.y /= magnitude;
  return v;
}

double angleBetweenVector2D(Vector2D a, Vector2D b) {
  double dotProduct = dotProductVector2D(a, b);
  double magnitudes = magnitudeVector2D(a) * magnitudeVector2D(b);
  return acos(dotProduct / magnitudes);
}

Motion moveTowards(Vector2D currentPosition, Vector2D targetPosition, double speed) {
  Vector2D direction = subtractVector2D(targetPosition, currentPosition);
  double angle = angleBetweenVector2D(direction, vector2D(1, 0));
  if (direction.y < 0) {
    angle = -angle;
  }
  double distance = magnitudeVector2D(direction);
  double time = distance / speed;
  return motion(angle, speed);
}

void updatePosition(Vector2D *currentPosition, Motion motion, double deltaTime) {
  Vector2D velocity = vector2D(cos(motion.angle) * motion.speed, sin(motion.angle) * motion.speed);
  *currentPosition = addVector2D(*currentPosition, velocity);
}

int main() {
  Vector2D currentPosition = vector2D(0, 0);
  Vector2D targetPosition = vector2D(100, 100);
  double speed = 10;
  double deltaTime = 0.01;

  while (magnitudeVector2D(subtractVector2D(currentPosition, targetPosition)) > 1) {
    Motion motion = moveTowards(currentPosition, targetPosition, speed);
    updatePosition(&currentPosition, motion, deltaTime);
    printf("Position: (%f, %f)\n", currentPosition.x, currentPosition.y);
  }

  return 0;
}