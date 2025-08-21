//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass;
  double distance;
  double orbital_speed;
  double rotation_speed;
  int color;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 59.2, 48.0, 0.0, 1},
  {"Venus", 0.815, 67.2, 35.0, 0.0, 2},
  {"Earth", 1.0, 93.0, 29.7, 0.0, 3},
  {"Mars", 0.643, 248.0, 24.0, 0.0, 4},
  {"Jupiter", 5.97e24, 520.0, 13.0, 0.0, 5},
  {"Saturn", 5.82e24, 886.0, 9.0, 0.0, 6},
  {"Uranus", 1.0e24, 2.86e9, 6.8, 0.0, 7},
  {"Neptune", 1.0e24, 4.52e9, 5.0, 0.0, 8}
};

void draw_planets(void) {
  for (int i = 0; i < NUM_PLANETS; i++) {
    switch (planets[i].color) {
      case 1:
        printf("Draw a red circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 2:
        printf("Draw a yellow circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 3:
        printf("Draw a green circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 4:
        printf("Draw a brown circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 5:
        printf("Draw a red-orange circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 6:
        printf("Draw a blue circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 7:
        printf("Draw a purple circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
      case 8:
        printf("Draw a gray circle of radius %f at distance %f from the center\n", planets[i].mass, planets[i].distance);
        break;
    }
  }
}

int main(void) {
  draw_planets();
  return 0;
}