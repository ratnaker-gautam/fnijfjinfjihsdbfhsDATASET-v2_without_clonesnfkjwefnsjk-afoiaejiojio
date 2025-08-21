//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 9

typedef struct Planet {
  char name[20];
  double mass, radius, distance, orbital_speed, revolution_speed;
  int color;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 2.2, 59.0, 48.0, 2, 1},
  {"Venus", 0.815, 6.3, 67.2, 35.0, 2, 2},
  {"Earth", 1.0, 6.3, 93.0, 29.7, 2, 3},
  {"Mars", 0.643, 6.3, 248.0, 24.0, 2, 4},
  {"Jupiter", 5.97e24, 69.9, 5.20e11, 13.0, 4, 5},
  {"Saturn", 5.30e24, 69.9, 9.54e11, 9.0, 4, 6},
  {"Uranus", 1.0e24, 69.9, 2.86e11, 6.8, 4, 7},
  {"Neptune", 1.0e24, 69.9, 4.52e11, 5.4, 4, 8},
  {"Pluto", 0.002, 1.2, 3.96e11, 2.2, 2, 9}
};

void draw_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    switch (planets[i].color) {
      case 1:
        printf("Drawing red planet %s...\n", planets[i].name);
        break;
      case 2:
        printf("Drawing yellow planet %s...\n", planets[i].name);
        break;
      case 3:
        printf("Drawing green planet %s...\n", planets[i].name);
        break;
      case 4:
        printf("Drawing blue planet %s...\n", planets[i].name);
        break;
      case 5:
        printf("Drawing orange planet %s...\n", planets[i].name);
        break;
      case 6:
        printf("Drawing purple planet %s...\n", planets[i].name);
        break;
      case 7:
        printf("Drawing pink planet %s...\n", planets[i].name);
        break;
      case 8:
        printf("Drawing gray planet %s...\n", planets[i].name);
        break;
      case 9:
        printf("Drawing brown planet %s...\n", planets[i].name);
        break;
    }
  }
}

int main() {
  draw_planets();
  return 0;
}