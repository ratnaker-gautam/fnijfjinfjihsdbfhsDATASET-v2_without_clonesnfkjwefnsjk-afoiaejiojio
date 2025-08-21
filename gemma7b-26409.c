//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
  char name[20];
  double mass;
  double distance;
  double orbital_speed;
  double angle;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 59.2, 48.0, 0.0},
  {"Venus", 0.815, 67.2, 35.0, 0.0},
  {"Earth", 1.0, 93.0, 29.7, 0.0},
  {"Mars", 0.643, 248.0, 24.0, 0.0},
  {"Jupiter", 5.9e-3, 5.20, 13.0, 0.0},
  {"Saturn", 0.699e-3, 9.54, 9.0, 0.0},
  {"Uranus", 0.43e-3, 19.2, 6.8, 0.0},
  {"Neptune", 0.51e-3, 29.8, 5.4, 0.0},
  {"Pluto", 0.002, 39.5, 2.2, 0.0}
};

void update_positions() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].distance = 1.5 * planets[i].distance * sin(planets[i].angle);
  }
}

void update_angles() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].angle += planets[i].orbital_speed * 0.01;
  }
}

int main() {
  int t = 0;

  while (1) {
    update_positions();
    update_angles();

    t++;
    if (t % 1000 == 0) {
      printf("Time: %d years\n", t);
    }
  }

  return 0;
}