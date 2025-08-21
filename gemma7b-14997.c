//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass, distance, orbitalSpeed, angularSpeed;
  int color;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 51.0, 48.0, 0.2, 1},
  {"Venus", 0.81, 67.2, 35.0, 0.0, 2},
  {"Earth", 1.0, 93.0, 29.7, 0.0, 3},
  {"Mars", 0.64, 248.0, 24.0, 0.0, 4},
  {"Jupiter", 5.9, 520.0, 13.0, 0.0, 5},
  {"Saturn", 5.8, 886.0, 9.0, 0.0, 6},
  {"Uranus", 1.0, 2.860e9, 6.8, 0.0, 7},
  {"Neptune", 1.0, 4.520e9, 5.0, 0.0, 8}
};

void drawSolarSystem(void) {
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
        printf("Draw a grey circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 6:
        printf("Draw a blue circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 7:
        printf("Draw a purple circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
      case 8:
        printf("Draw a cyan circle at (%f, %f) with radius %f.\n", planets[i].distance, 0.0, planets[i].mass);
        break;
    }
  }
}

int main() {
  drawSolarSystem();

  return 0;
}