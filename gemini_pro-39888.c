//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8
#define G 6.67408e-11
#define M_EARTH 5.972e24
#define AU 149.6e9

typedef struct {
  double mass;
  double radius;
  double position[3];
  double velocity[3];
} Planet;

Planet planets[NUM_PLANETS] = {
  {M_EARTH, 6.371e6, {0, 0, 0}, {0, 30000, 0}},
  {1.989e30, 6.963e8, {0, AU, 0}, {0, 24000, 0}},
  {5.684e26, 3.397e6, {0, 2 * AU, 0}, {0, 20000, 0}},
  {8.683e25, 2.440e6, {0, 3 * AU, 0}, {0, 18000, 0}},
  {1.024e26, 6.052e6, {0, 4 * AU, 0}, {0, 16000, 0}},
  {1.899e27, 6.027e6, {0, 5 * AU, 0}, {0, 14000, 0}},
  {5.684e26, 2.536e6, {0, 6 * AU, 0}, {0, 12000, 0}},
  {8.683e25, 1.711e6, {0, 7 * AU, 0}, {0, 10000, 0}}
};

void calculate_forces(Planet *planets, int num_planets) {
  int i, j;
  for (i = 0; i < num_planets; i++) {
    for (j = i + 1; j < num_planets; j++) {
      double dx = planets[i].position[0] - planets[j].position[0];
      double dy = planets[i].position[1] - planets[j].position[1];
      double dz = planets[i].position[2] - planets[j].position[2];
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double force = G * planets[i].mass * planets[j].mass / (r * r);
      planets[i].velocity[0] += force * dx / r;
      planets[i].velocity[1] += force * dy / r;
      planets[i].velocity[2] += force * dz / r;
      planets[j].velocity[0] -= force * dx / r;
      planets[j].velocity[1] -= force * dy / r;
      planets[j].velocity[2] -= force * dz / r;
    }
  }
}

void update_positions(Planet *planets, int num_planets, double dt) {
  int i;
  for (i = 0; i < num_planets; i++) {
    planets[i].position[0] += planets[i].velocity[0] * dt;
    planets[i].position[1] += planets[i].velocity[1] * dt;
    planets[i].position[2] += planets[i].velocity[2] * dt;
  }
}

int main() {
  int i, t;
  double dt = 86400;  // one day in seconds
  for (t = 0; t < 365; t++) {
    calculate_forces(planets, NUM_PLANETS);
    update_positions(planets, NUM_PLANETS, dt);
    for (i = 0; i < NUM_PLANETS; i++) {
      printf("%d %f %f %f\n", i, planets[i].position[0], planets[i].position[1], planets[i].position[2]);
    }
  }
  return 0;
}