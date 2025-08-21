//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
// Solar System Simulation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Constants
#define G 6.67408e-11 // Gravitational constant
#define AU 149597890 // Average distance between Earth and Sun
#define EARTH_MASS 5.97237e24 // Mass of Earth
#define SUN_MASS 1.9891e30 // Mass of Sun
#define DAYS_PER_YEAR 365.24 // Days in a year

// Structures
typedef struct {
  double x, y, z;
} Vector;

typedef struct {
  double mass;
  Vector pos;
  Vector vel;
} Body;

// Functions
void init(Body *bodies, int n) {
  for (int i = 0; i < n; i++) {
    bodies[i].mass = (i == 0) ? SUN_MASS : EARTH_MASS;
    bodies[i].pos.x = 0;
    bodies[i].pos.y = 0;
    bodies[i].pos.z = (i == 0) ? 0 : AU;
    bodies[i].vel.x = 0;
    bodies[i].vel.y = 0;
    bodies[i].vel.z = 0;
  }
}

void update(Body *bodies, int n, double dt) {
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      double rx = bodies[j].pos.x - bodies[i].pos.x;
      double ry = bodies[j].pos.y - bodies[i].pos.y;
      double rz = bodies[j].pos.z - bodies[i].pos.z;
      double r2 = rx * rx + ry * ry + rz * rz;
      double force = G * bodies[i].mass * bodies[j].mass / r2;
      double ax = force * rx / r2;
      double ay = force * ry / r2;
      double az = force * rz / r2;
      bodies[i].vel.x += ax * dt;
      bodies[i].vel.y += ay * dt;
      bodies[i].vel.z += az * dt;
      bodies[j].vel.x -= ax * dt;
      bodies[j].vel.y -= ay * dt;
      bodies[j].vel.z -= az * dt;
    }
    bodies[i].pos.x += bodies[i].vel.x * dt;
    bodies[i].pos.y += bodies[i].vel.y * dt;
    bodies[i].pos.z += bodies[i].vel.z * dt;
  }
}

void print(Body *bodies, int n) {
  for (int i = 0; i < n; i++) {
    printf("Body %d: (%.3f, %.3f, %.3f), (%.3f, %.3f, %.3f)\n", i,
      bodies[i].pos.x, bodies[i].pos.y, bodies[i].pos.z,
      bodies[i].vel.x, bodies[i].vel.y, bodies[i].vel.z);
  }
}

int main() {
  srand(time(NULL));
  const int n = 2; // Number of bodies
  Body bodies[n];
  init(bodies, n);
  double dt = 0.01; // Time step
  double t = 0; // Time
  while (t < 10 * DAYS_PER_YEAR) {
    update(bodies, n, dt);
    print(bodies, n);
    t += dt;
  }
  return 0;
}