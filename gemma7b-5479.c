//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: futuristic
#include <stdio.h>
#include <math.h>

#define PI 3.14159

typedef struct CelestialBody
{
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} CelestialBody;

CelestialBody bodies[] =
{
  {"Sun", 998000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mercury", 0.055, -2.58e11, 0.0, 0.0, 2.93e3, 0.0, 0.0, 0.0},
  {"Venus", 0.815, -2.31e11, 0.0, 0.0, 6.0e3, 0.0, 0.0, 0.0},
  {"Earth", 0.059, -2.30e11, 0.0, 0.0, 0.0, 2.93e3, 0.0, 0.0},
  {"Mars", 0.048, -2.28e11, 0.0, 0.0, 0.0, 2.46e3, 0.0, 0.0}
};

void update_positions()
{
  double dt = 0.01;
  for (int i = 0; i < 5; i++)
  {
    double ax = bodies[i].vx * dt;
    double ay = bodies[i].vy * dt;
    double az = bodies[i].vz * dt;

    bodies[i].x += ax * dt;
    bodies[i].y += ay * dt;
    bodies[i].z += az * dt;
  }
}

void draw_celestial_bodies()
{
  for (int i = 0; i < 5; i++)
  {
    printf("%s: (%f, %f, %f)\n", bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].z);
  }
}

int main()
{
  update_positions();
  draw_celestial_bodies();

  return 0;
}