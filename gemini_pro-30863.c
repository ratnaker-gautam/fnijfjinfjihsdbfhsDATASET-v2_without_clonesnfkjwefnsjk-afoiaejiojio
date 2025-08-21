//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Romeo and Juliet
// The night of stars, where love's sweet tale unfolds,
// A cosmic dance, a gravity's embrace.
// Two stars, fair Juliet and Romeo bold,
// Entwined in orbits, a celestial chase.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Planet {
  double mass;
  double x;
  double y;
  double vx;
  double vy;
} Planet;

#define G 6.674e-11  // Gravitational constant (N m^2 kg^-2)

int main() {
  // Define our celestial lovebirds
  Planet Juliet = { 1e25, 1e12, 0, 0, 2000 };
  Planet Romeo = { 1e25, -1e12, 0, 0, -2000 };

  // Let the cosmic dance begin, through time's eternal run
  const double dt = 1800;  // Timestep (s)
  const int nSteps = 5000;  // Number of timesteps

  // Gravity's sweet serenade, an eternal ballet
  for (int i = 0; i < nSteps; i++) {
    // Calculate the force of attraction
    double dx = Romeo.x - Juliet.x;
    double dy = Romeo.y - Juliet.y;
    double r = sqrt(dx * dx + dy * dy);
    double force = G * Juliet.mass * Romeo.mass / (r * r);

    // Update Romeo and Juliet's velocities
    Romeo.vx += dt * force * dx / r;
    Romeo.vy += dt * force * dy / r;

    // Update Romeo and Juliet's positions
    Romeo.x += dt * Romeo.vx;
    Romeo.y += dt * Romeo.vy;

    // Print their positions, a celestial symphony
    printf("%lf %lf %lf %lf\n", Juliet.x, Juliet.y, Romeo.x, Romeo.y);
  }

  return 0;
}