//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67e-11  // Gravitational constant

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Body;

Body bodies[] = {
  { 1.989e30, 0, 0, 0, 0, 0, 0 },  // Sun
  { 5.972e24, 0.387e11, 0, 0, 0, 122.4e3, 0 },  // Mercury
  { 4.869e24, 0.723e11, 0, 0, 0, 107.4e3, 0 },  // Venus
  { 5.972e24, 1.082e11, 0, 0, 0, 96.9e3, 0 },  // Earth
  { 1.899e27, 1.5e11, 0, 0, 0, 47.4e3, 0 },  // Mars
  { 8.683e28, 2.279e11, 0, 0, 0, 24.1e3, 0 },  // Jupiter
  { 1.083e29, 2.794e11, 0, 0, 0, 13.1e3, 0 },  // Saturn
  { 8.683e28, 3.524e11, 0, 0, 0, 9.7e3, 0 },  // Uranus
  { 1.024e29, 4.495e11, 0, 0, 0, 6.8e3, 0 },  // Neptune
};

const int num_bodies = sizeof(bodies) / sizeof(Body);

void calculate_forces(Body *bodies, int num_bodies) {
  for (int i = 0; i < num_bodies; i++) {
    bodies[i].vx = 0;
    bodies[i].vy = 0;
    bodies[i].vz = 0;
    for (int j = 0; j < num_bodies; j++) {
      if (i == j) continue;
      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double dz = bodies[j].z - bodies[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * bodies[i].mass * bodies[j].mass / (r * r);
      bodies[i].vx += f * dx / r;
      bodies[i].vy += f * dy / r;
      bodies[i].vz += f * dz / r;
    }
  }
}

void update_positions(Body *bodies, int num_bodies, double dt) {
  for (int i = 0; i < num_bodies; i++) {
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].z += bodies[i].vz * dt;
  }
}

int main() {
  double dt = 1e3;  // Time step (seconds)
  for (int i = 0; i < 1000; i++) {
    calculate_forces(bodies, num_bodies);
    update_positions(bodies, num_bodies, dt);
    printf("Time: %e\n", i * dt);
    for (int j = 0; j < num_bodies; j++) {
      printf("Body %d: (%.2e, %.2e, %.2e)\n", j, bodies[j].x, bodies[j].y, bodies[j].z);
    }
    printf("\n");
  }
  return 0;
}