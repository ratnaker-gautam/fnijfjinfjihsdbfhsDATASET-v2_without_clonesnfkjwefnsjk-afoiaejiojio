//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define N 1000 // Number of planets
#define DT 0.001 // Time step

typedef struct {
  double m; // Mass
  double x; // X-coordinate
  double y; // Y-coordinate
  double vx; // X-velocity
  double vy; // Y-velocity
} planet;

planet planets[N];

void initialize() {
  // Randomly initialize planet masses and positions
  for (int i = 0; i < N; i++) {
    planets[i].m = rand() % 1000000;
    planets[i].x = rand() % 1000000;
    planets[i].y = rand() % 1000000;
    planets[i].vx = 0;
    planets[i].vy = 0;
  }
}

void calculateForces() {
  // Calculate the gravitational forces between all pairs of planets
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double r = sqrt(dx * dx + dy * dy);
      double f = G * planets[i].m * planets[j].m / (r * r);
      planets[i].vx += f * dx / r * DT;
      planets[i].vy += f * dy / r * DT;
      planets[j].vx -= f * dx / r * DT;
      planets[j].vy -= f * dy / r * DT;
    }
  }
}

void updatePositions() {
  // Update the positions of all planets
  for (int i = 0; i < N; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
  }
}

void output() {
  // Print the positions of all planets
  for (int i = 0; i < N; i++) {
    printf("%lf %lf\n", planets[i].x, planets[i].y);
  }
}

int main() {
  // Initialize the planets
  initialize();

  // Main simulation loop
  for (int t = 0; t < 10000; t++) {
    // Calculate the forces between all pairs of planets
    calculateForces();

    // Update the positions of all planets
    updatePositions();

    // Output the positions of all planets
    output();
  }

  return 0;
}