//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// define the mass of each planet
#define MASS_EARTH 5.972e24 // kg
#define MASS_MOON  7.348e22 // kg

// define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// define the time step
#define DT 1000 // s

// define the number of planets
#define NP 2

// define the struct for each planet
typedef struct {
  double m; // kg
  double x; // m
  double y; // m
  double z; // m
  double vx; // m/s
  double vy; // m/s
  double vz; // m/s
} planet;

// create an array of planets
planet planets[NP];

// initialize the planets
void initPlanets() {
  // set the mass of each planet
  planets[0].m = MASS_EARTH;
  planets[1].m = MASS_MOON;

  // set the initial position and velocity of each planet
  planets[0].x = 0;
  planets[0].y = 0;
  planets[0].z = 0;
  planets[0].vx = 0;
  planets[0].vy = 0;
  planets[0].vz = 0;

  planets[1].x = 3.844e8;
  planets[1].y = 0;
  planets[1].z = 0;
  planets[1].vx = 0;
  planets[1].vy = 1022;
  planets[1].vz = 0;
}

// calculate the gravitational force between two planets
void calcForce(planet *p1, planet *p2) {
  // calculate the distance between the two planets
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double dz = p2->z - p1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);

  // calculate the gravitational force
  double f = G * p1->m * p2->m / (r * r);

  // calculate the direction of the force
  double Fx = f * dx / r;
  double Fy = f * dy / r;
  double Fz = f * dz / r;

  // apply the force to each planet
  p1->vx += Fx / p1->m * DT;
  p1->vy += Fy / p1->m * DT;
  p1->vz += Fz / p1->m * DT;
  p2->vx -= Fx / p2->m * DT;
  p2->vy -= Fy / p2->m * DT;
  p2->vz -= Fz / p2->m * DT;
}

// update the position and velocity of each planet
void updatePlanets() {
  // calculate the gravitational force between each pair of planets
  for (int i = 0; i < NP; i++) {
    for (int j = i + 1; j < NP; j++) {
      calcForce(&planets[i], &planets[j]);
    }
  }

  // update the position and velocity of each planet
  for (int i = 0; i < NP; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
    planets[i].z += planets[i].vz * DT;
  }
}

// print the position and velocity of each planet
void printPlanets() {
  for (int i = 0; i < NP; i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f)\n",
           i + 1, planets[i].x / 1e6, planets[i].y / 1e6, planets[i].z / 1e6);
    printf("          (%.2f, %.2f, %.2f)\n",
           planets[i].vx * 86400 / 1e6, planets[i].vy * 86400 / 1e6, planets[i].vz * 86400 / 1e6);
  }
}

// main function
int main() {
  // initialize the planets
  initPlanets();

  // loop over the time steps
  for (int i = 0; i < 10000; i++) {
    // update the planets
    updatePlanets();

    // print the planets
    printPlanets();
  }

  return 0;
}