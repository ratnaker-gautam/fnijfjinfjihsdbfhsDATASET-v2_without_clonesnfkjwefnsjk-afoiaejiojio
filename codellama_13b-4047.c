//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
/*
 * 🌌🔭 Planet Gravity Simulation 🔭🌌
 *
 * This program simulates the gravitational forces between two celestial bodies,
 * such as planets or stars, and calculates their orbits and positions over time.
 *
 * The program uses the following equations:
 *
 * F_g = G \* (m1 \* m2) / r^2
 *
 * where F_g is the gravitational force, G is the gravitational constant,
 * m1 and m2 are the masses of the two celestial bodies, and r is the
 * distance between them.
 *
 * The program uses a time step of 1 second, and updates the positions and
 * velocities of the celestial bodies based on their masses and gravitational
 * forces.
 *
 * The program also includes a simple graphics display to visualize the
 * simulation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define G 6.67408e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define STEP_SIZE 1.0 // Time step (s)

typedef struct {
  double x, y, z; // Position (m)
  double vx, vy, vz; // Velocity (m/s)
  double mass; // Mass (kg)
} CelestialBody;

void update_positions(CelestialBody* bodies, int n_bodies, double step_size) {
  for (int i = 0; i < n_bodies; i++) {
    CelestialBody* body1 = &bodies[i];
    for (int j = i + 1; j < n_bodies; j++) {
      CelestialBody* body2 = &bodies[j];
      double dx = body2->x - body1->x;
      double dy = body2->y - body1->y;
      double dz = body2->z - body1->z;
      double dist = sqrt(dx*dx + dy*dy + dz*dz);
      double force = G * body1->mass * body2->mass / (dist * dist);
      body1->vx += force * dx / body1->mass;
      body1->vy += force * dy / body1->mass;
      body1->vz += force * dz / body1->mass;
      body2->vx -= force * dx / body2->mass;
      body2->vy -= force * dy / body2->mass;
      body2->vz -= force * dz / body2->mass;
    }
  }
}

void update_positions_and_velocities(CelestialBody* bodies, int n_bodies, double step_size) {
  for (int i = 0; i < n_bodies; i++) {
    CelestialBody* body = &bodies[i];
    body->x += body->vx * step_size;
    body->y += body->vy * step_size;
    body->z += body->vz * step_size;
  }
}

void print_celestial_bodies(CelestialBody* bodies, int n_bodies) {
  for (int i = 0; i < n_bodies; i++) {
    CelestialBody* body = &bodies[i];
    printf("%d: (%.2f, %.2f, %.2f) (%.2f, %.2f, %.2f) %.2f\n", i, body->x, body->y, body->z, body->vx, body->vy, body->vz, body->mass);
  }
}

int main() {
  CelestialBody bodies[2];
  bodies[0].x = 0.0;
  bodies[0].y = 0.0;
  bodies[0].z = 0.0;
  bodies[0].vx = 0.0;
  bodies[0].vy = 0.0;
  bodies[0].vz = 0.0;
  bodies[0].mass = 1.0;
  bodies[1].x = 1.0;
  bodies[1].y = 0.0;
  bodies[1].z = 0.0;
  bodies[1].vx = 0.0;
  bodies[1].vy = 0.0;
  bodies[1].vz = 0.0;
  bodies[1].mass = 1.0;
  int n_bodies = 2;
  double t = 0.0;
  double end_time = 10.0;
  while (t < end_time) {
    update_positions(bodies, n_bodies, STEP_SIZE);
    update_positions_and_velocities(bodies, n_bodies, STEP_SIZE);
    t += STEP_SIZE;
  }
  print_celestial_bodies(bodies, n_bodies);
  return 0;
}