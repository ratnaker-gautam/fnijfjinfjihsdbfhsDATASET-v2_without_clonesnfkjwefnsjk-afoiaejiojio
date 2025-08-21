//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 9

typedef struct Planet {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double dx;
  double dy;
  double dz;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Sun", 330000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mercury", 0.05, -2.0, 0.0, 0.0, -0.01, 0.0, 0.0, 0.0},
  {"Venus", 0.8, -1.0, 0.0, 0.0, -0.005, 0.0, 0.0, 0.0},
  {"Earth", 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
  {"Mars", 0.1, 1.0, 0.0, 0.0, -0.002, 0.0, 0.0, 0.0},
  {"Jupiter", 500, 2.0, 0.0, 0.0, -0.001, 0.0, 0.0, 0.0},
  {"Saturn", 500, 3.0, 0.0, 0.0, -0.0005, 0.0, 0.0, 0.0},
  {"Uranus", 500, 4.0, 0.0, 0.0, -0.0002, 0.0, 0.0, 0.0},
  {"Neptune", 500, 5.0, 0.0, 0.0, -0.0001, 0.0, 0.0, 0.0}
};

void update_planets() {
  time_t t = time(NULL);
  int dt = t % 1000;
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x += planets[i].dx * dt / 1000.0;
    planets[i].y += planets[i].dy * dt / 1000.0;
    planets[i].z += planets[i].dz * dt / 1000.0;
  }
}

void draw_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%s at (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
  }
}

int main() {
  update_planets();
  draw_planets();
  return 0;
}