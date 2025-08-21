//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun
#define M_SUN 1.989e30 // kg

// Define the masses of the planets
#define M_MERCURY 3.30e23 // kg
#define M_VENUS 4.86e24 // kg
#define M_EARTH 5.97e24 // kg
#define M_MARS 6.42e23 // kg
#define M_JUPITER 1.89e27 // kg
#define M_SATURN 5.68e26 // kg
#define M_URANUS 8.68e25 // kg
#define M_NEPTUNE 1.02e26 // kg

// Define the gravitational constant
#define G 6.67e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1000 // s

// Define the number of planets
#define N_PLANETS 8

// Define the structure of a planet
typedef struct {
  double mass; // kg
  double x; // m
  double y; // m
  double vx; // m/s
  double vy; // m/s
} planet;

// Initialize the planets
planet planets[] = {
  {M_SUN, 0, 0, 0, 0},
  {M_MERCURY, 5.79e10, 0, 0, -47400},
  {M_VENUS, 1.08e11, 0, 0, -35000},
  {M_EARTH, 1.50e11, 0, 0, -30000},
  {M_MARS, 2.28e11, 0, 0, -24000},
  {M_JUPITER, 7.78e11, 0, 0, -13000},
  {M_SATURN, 1.43e12, 0, 0, -9000},
  {M_URANUS, 2.87e12, 0, 0, -6800},
  {M_NEPTUNE, 4.50e12, 0, 0, -5400},
};

// Calculate the force between two planets
void calculate_force(planet *p1, planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double f = G * p1->mass * p2->mass / (r * r);
  p1->vx += f * dx / r * DT;
  p1->vy += f * dy / r * DT;
  p2->vx -= f * dx / r * DT;
  p2->vy -= f * dy / r * DT;
}

// Update the positions and velocities of the planets
void update_planets() {
  for (int i = 0; i < N_PLANETS; i++) {
    for (int j = i + 1; j < N_PLANETS; j++) {
      calculate_force(&planets[i], &planets[j]);
    }
  }

  for (int i = 0; i < N_PLANETS; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

// Print the positions of the planets
void print_planets() {
  for (int i = 0; i < N_PLANETS; i++) {
    printf("Planet %d: (%.2lf, %.2lf)\n", i, planets[i].x, planets[i].y);
  }
}

// Main function
int main() {
  // Simulate the Solar System for 100000 time steps
  for (int i = 0; i < 100000; i++) {
    update_planets();
  }

  // Print the positions of the planets
  print_planets();

  return 0;
}