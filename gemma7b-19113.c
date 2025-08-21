//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
  char name[20];
  double mass, distance, speed, orbital_period;
  int color;
} Planet;

Planet planets[NUM_PLANETS] = {
  {"Mercury", 0.055, 58.2, 0.24, 87, 1},
  {"Venus", 0.81, 67.2, 0.02, 225, 2},
  {"Earth", 1.0, 93.0, 0.01, 365, 3},
  {"Mars", 0.64, 248.2, 0.04, 687, 4},
  {"Jupiter", 5.9, 5.20, 0.09, 483, 5},
  {"Saturn", 0.95, 9.54, 0.06, 10.76, 6},
  {"Uranus", 0.05, 29.2, 0.00, 840, 7},
  {"Neptune", 0.06, 44.3, 0.00, 1610, 8}
};

void draw_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    switch (planets[i].color) {
      case 1:
        printf("Draw a red circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 2:
        printf("Draw a green circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 3:
        printf("Draw a blue circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 4:
        printf("Draw a brown circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 5:
        printf("Draw a yellow circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 6:
        printf("Draw a grey circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 7:
        printf("Draw a cyan circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
      case 8:
        printf("Draw a violet circle of mass %f at distance %f with speed %f and orbital period %f\n", planets[i].mass, planets[i].distance, planets[i].speed, planets[i].orbital_period);
        break;
    }
  }
}

int main() {
  draw_planets();

  return 0;
}