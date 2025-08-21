//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: happy
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass, distance, speed;
  int colour;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 51.8, 48.0, 1},
  {"Venus", 0.816, 67.2, 46.0, 2},
  {"Earth", 1.0, 92.9, 46.0, 3},
  {"Mars", 0.643, 248.0, 46.0, 4},
  {"Jupiter", 5.972, 520.0, 46.0, 5},
  {"Saturn", 5.882, 886.0, 46.0, 6},
  {"Uranus", 1.058, 2.860e9, 46.0, 7},
  {"Neptune", 1.033, 2.790e9, 46.0, 8}
};

void draw_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    switch (planets[i].colour) {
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
        printf("Drawing brown planet %s...\n", planets[i].name);
        break;
      case 5:
        printf("Drawing orange planet %s...\n", planets[i].name);
        break;
      case 6:
        printf("Drawing blue planet %s...\n", planets[i].name);
        break;
      case 7:
        printf("Drawing purple planet %s...\n", planets[i].name);
        break;
      case 8:
        printf("Drawing gray planet %s...\n", planets[i].name);
        break;
    }
  }
}

int main() {
  draw_planets();

  return 0;
}