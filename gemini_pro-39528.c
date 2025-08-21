//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the number of planets
#define N 100

// Define the planet structure
typedef struct planet {
  double mass;
  double x;
  double y;
  double vx;
  double vy;
} planet;

// Create an array of planets
planet planets[N];

// Initialize the planets
void init_planets() {
  for (int i = 0; i < N; i++) {
    planets[i].mass = 1e24;
    planets[i].x = 1e8 * (drand48() - 0.5);
    planets[i].y = 1e8 * (drand48() - 0.5);
    planets[i].vx = 1e3 * (drand48() - 0.5);
    planets[i].vy = 1e3 * (drand48() - 0.5);
  }
}

// Calculate the gravitational force between two planets
void calc_force(planet *p1, planet *p2) {
  double dx = p2->x - p1->x;
  double dy = p2->y - p1->y;
  double r = sqrt(dx * dx + dy * dy);
  double f = G * p1->mass * p2->mass / (r * r);
  p1->vx += f * dx / r;
  p1->vy += f * dy / r;
  p2->vx -= f * dx / r;
  p2->vy -= f * dy / r;
}

// Update the positions and velocities of the planets
void update_planets() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calc_force(&planets[i], &planets[j]);
    }
  }
  for (int i = 0; i < N; i++) {
    planets[i].x += planets[i].vx;
    planets[i].y += planets[i].vy;
  }
}

// Draw the planets
void draw_planets() {
  for (int i = 0; i < N; i++) {
    printf("%f %f\n", planets[i].x, planets[i].y);
  }
}

// Main function
int main() {
  init_planets();
  for (int i = 0; i < 10000; i++) {
    update_planets();
  }
  draw_planets();
  return 0;
}