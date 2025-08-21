//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1 // Timestep

// Planet struct, x, y are position coordinates, vx, vy are velocity components, m is mass
typedef struct {
  double x;
  double y;
  double vx;
  double vy;
  double m;
} Planet;

// Function to calculate the force between two planets
void calculate_force(Planet *p1, Planet *p2, double *fx, double *fy) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double f = G * p1->m * p2->m / (r * r);
  *fx = f * dx / r;
  *fy = f * dy / r;
}

// Function to update the velocity and position of a planet
void update_planet(Planet *p, double fx, double fy) {
  // Update velocity
  p->vx += fx / p->m * DT;
  p->vy += fy / p->m * DT;

  // Update position
  p->x += p->vx * DT;
  p->y += p->vy * DT;
}

// Main function
int main() {
  // Create 2 planets
  Planet p1 = {0, 0, 0, 0, 1e24}; // {x, y, vx, vy, m}
  Planet p2 = {1e11, 0, 0, 1e3, 1e24};

  // Simulation loop
  for (int i = 0; i < 1000; i++) {
    // Calculate the forces between the planets
    double fx1, fy1, fx2, fy2;
    calculate_force(&p1, &p2, &fx1, &fy1);
    calculate_force(&p2, &p1, &fx2, &fy2);

    // Update the planets' velocities and positions
    update_planet(&p1, fx1, fy1);
    update_planet(&p2, fx2, fy2);
  }

  // Print the final positions of the planets
  printf("Planet 1: (%.2f, %.2f)\n", p1.x, p1.y);
  printf("Planet 2: (%.2f, %.2f)\n", p2.x, p2.y);

  return 0;
}