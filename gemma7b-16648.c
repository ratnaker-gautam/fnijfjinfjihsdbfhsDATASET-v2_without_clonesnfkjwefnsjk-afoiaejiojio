//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass, distance, orbitalSpeed, rotationSpeed;
  int color;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Sun", 998000, 0, 0, 0, 0},
  {"Mercury", 0.055, 59, 29.6, 0, 1},
  {"Venus", 0.815, 62, 24.0, 0, 2},
  {"Earth", 1.0, 93, 16.0, 0, 3},
  {"Mars", 0.105, 248, 24.0, 0, 4},
  {"Jupiter", 530, 520, 13.0, 0, 5},
  {"Saturn", 95, 886, 9.0, 0, 6},
  {"Uranus", 0.05, 1920, 7.0, 0, 7}
};

void draw_planets(void) {
  int i;

  for (i = 0; i < NUM_PLANETS; i++) {
    switch (planets[i].color) {
      case 1:
        printf("Draw a red circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 2:
        printf("Draw a yellow circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 3:
        printf("Draw a green circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 4:
        printf("Draw a brown circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 5:
        printf("Draw a red-orange circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 6:
        printf("Draw a blue circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 7:
        printf("Draw a purple circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
    }
  }
}

int main(void) {
  draw_planets();

  return 0;
}