//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Define the masses of the planets and the sun in solar masses */
#define M_SUN 1.0
#define M_MERCURY 0.0000003302
#define M_VENUS 0.000002447
#define M_EARTH 0.000003003
#define M_MARS 0.0000004867
#define M_JUPITER 0.000954792
#define M_SATURN 0.000285886
#define M_URANUS 0.000043662
#define M_NEPTUNE 0.000051513

/* Define the gravitational constant */
#define G 6.67408e-11

/* Define the time step */
#define DT 1000

/* Define the number of planets */
#define NUM_PLANETS 8

/* Define the structure of a planet */
typedef struct {
  double m; /* Mass of the planet in solar masses */
  double x; /* X-coordinate of the planet in AU */
  double y; /* Y-coordinate of the planet in AU */
  double vx; /* X-velocity of the planet in AU/day */
  double vy; /* Y-velocity of the planet in AU/day */
} planet;

/* Create an array of planets */
planet planets[NUM_PLANETS] = {
  {M_SUN, 0.0, 0.0, 0.0, 0.0},
  {M_MERCURY, 0.387, 0.0, 0.047, 0.0},
  {M_VENUS, 0.723, 0.0, 0.035, 0.0},
  {M_EARTH, 1.0, 0.0, 0.030, 0.0},
  {M_MARS, 1.524, 0.0, 0.024, 0.0},
  {M_JUPITER, 5.2, 0.0, 0.013, 0.0},
  {M_SATURN, 9.54, 0.0, 0.010, 0.0},
  {M_URANUS, 19.22, 0.0, 0.007, 0.0},
  {M_NEPTUNE, 30.11, 0.0, 0.006, 0.0}
};

/* Calculate the gravitational force between two planets */
void calc_force(planet *p1, planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double f = G * p1->m * p2->m / (r * r);
  p1->vx += f * dx / r * DT;
  p1->vy += f * dy / r * DT;
  p2->vx += -f * dx / r * DT;
  p2->vy += -f * dy / r * DT;
}

/* Update the positions and velocities of the planets */
void update_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    for (int j = i + 1; j < NUM_PLANETS; j++) {
      calc_force(&planets[i], &planets[j]);
    }
  }
  for (int i = 0; i < NUM_PLANETS; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

/* Print the positions of the planets */
void print_planets() {
  for (int i = 0; i < NUM_PLANETS; i++) {
    printf("%f %f\n", planets[i].x, planets[i].y);
  }
}

/* Main function */
int main() {
  for (int i = 0; i < 10000; i++) {
    update_planets();
  }
  print_planets();
  return 0;
}