//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: satisfied
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define N 10 // Number of planets
#define G 6.67408e-11 // Gravitational constant in SI units

struct planet {
  double mass; // Mass in kilograms
  double x; // Position in meters
  double y; // Position in meters
  double vx; // Velocity in meters per second
  double vy; // Velocity in meters per second
};

void update_positions(struct planet *planets, double dt) {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      // Calculate the force between the two planets
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dr = sqrt(dx * dx + dy * dy);
      double force = G * planets[i].mass * planets[j].mass / (dr * dr);

      // Calculate the acceleration on the first planet
      planets[i].vx += force * dx / dr / planets[i].mass * dt;
      planets[i].vy += force * dy / dr / planets[i].mass * dt;

      // Calculate the acceleration on the second planet
      planets[j].vx -= force * dx / dr / planets[j].mass * dt;
      planets[j].vy -= force * dy / dr / planets[j].mass * dt;
    }

    // Update the positions of the planets
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
  }
}

void print_positions(struct planet *planets) {
  for (int i = 0; i < N; i++) {
    printf("(%.2f, %.2f)\n", planets[i].x, planets[i].y);
  }
}

int main() {
  // Initialize the planets
  struct planet planets[N];
  for (int i = 0; i < N; i++) {
    planets[i].mass = 1e24; // 1 Earth mass
    planets[i].x = 1e11 * (i + 1); // 100 million kilometers
    planets[i].y = 0;
    planets[i].vx = 0;
    planets[i].vy = 0;
  }

  // Update the positions of the planets for 1000 time steps
  double dt = 1000;
  for (int i = 0; i < 1000; i++) {
    update_positions(planets, dt);
  }

  // Print the positions of the planets
  print_positions(planets);

  return 0;
}