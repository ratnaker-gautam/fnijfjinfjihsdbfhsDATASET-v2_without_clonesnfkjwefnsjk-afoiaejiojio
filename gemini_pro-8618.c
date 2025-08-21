//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 1 // Time step

// Planet struct
typedef struct {
  double mass;
  double x;
  double y;
  double vx;
  double vy;
} Planet;

// Function to calculate the gravitational force between two planets
void calc_force(Planet *p1, Planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy); // Distance between planets

  // Gravitational force
  double f = G * p1->mass * p2->mass / (r * r);
  
  // Calculate force components
  p1->vx += f * dx / r * DT;
  p1->vy += f * dy / r * DT;
  p2->vx -= f * dx / r * DT;
  p2->vy -= f * dy / r * DT;
}

// Function to update the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets) {
  for (int i = 0; i < num_planets; i++) {
    for (int j = i + 1; j < num_planets; j++) {
      // Calculate gravitational force between planets
      calc_force(&planets[i], &planets[j]);
    }
    
    // Update planet positions and velocities
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

// Main function
int main() {
  // Initialize planets
  Planet planets[] = {
    {1e24, 0, 0, 0, 0}, // Sun
    {5.972e24, 1e11, 0, 0, 29783}, // Earth
    {1.899e27, 2e11, 0, 0, 13070}, // Jupiter
  };
  int num_planets = sizeof(planets) / sizeof(planets[0]);

  // Run simulation
  for (int i = 0; i < 10000; i++) {
    // Update planets
    update_planets(planets, num_planets);
    
    // Print planet positions
    for (int j = 0; j < num_planets; j++) {
      printf("Planet %d: (%lf, %lf)\n", j + 1, planets[j].x, planets[j].y);
    }
  }

  return 0;
}