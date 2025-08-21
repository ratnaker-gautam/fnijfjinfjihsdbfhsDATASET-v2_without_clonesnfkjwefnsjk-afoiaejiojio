//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 10000  // Number of particles
#define DT 0.001  // Time step
#define G 6.67e-11  // Gravitational constant

typedef struct {
  double m;  // Mass
  double x, y, z;  // Position
  double vx, vy, vz;  // Velocity
} Particle;

Particle particles[N];

void initialize_particles() {
  for (int i = 0; i < N; i++) {
    particles[i].m = 1.0;
    particles[i].x = rand() / (double)RAND_MAX * 100.0;
    particles[i].y = rand() / (double)RAND_MAX * 100.0;
    particles[i].z = rand() / (double)RAND_MAX * 100.0;
    particles[i].vx = 0.0;
    particles[i].vy = 0.0;
    particles[i].vz = 0.0;
  }
}

void update_forces() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = particles[j].x - particles[i].x;
      double dy = particles[j].y - particles[i].y;
      double dz = particles[j].z - particles[i].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);

      double force = G * particles[i].m * particles[j].m / (r * r);
      double ax = force * dx / r;
      double ay = force * dy / r;
      double az = force * dz / r;

      particles[i].vx += ax * DT;
      particles[i].vy += ay * DT;
      particles[i].vz += az * DT;

      particles[j].vx -= ax * DT;
      particles[j].vy -= ay * DT;
      particles[j].vz -= az * DT;
    }
  }
}

void update_positions() {
  for (int i = 0; i < N; i++) {
    particles[i].x += particles[i].vx * DT;
    particles[i].y += particles[i].vy * DT;
    particles[i].z += particles[i].vz * DT;
  }
}

int main() {
  initialize_particles();

  for (int i = 0; i < 100000; i++) {
    update_forces();
    update_positions();
  }

  return 0;
}