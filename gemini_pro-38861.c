//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define dt 0.001  // time step
#define N 1000 // number of particles

typedef struct {
  double x, y, z;  // position
  double vx, vy, vz;  // velocity
  double m;  // mass
} particle;

particle particles[N];

void init_particles() {
  for (int i = 0; i < N; i++) {
    particles[i].x = (double)rand() / RAND_MAX;
    particles[i].y = (double)rand() / RAND_MAX;
    particles[i].z = (double)rand() / RAND_MAX;
    particles[i].vx = (double)rand() / RAND_MAX;
    particles[i].vy = (double)rand() / RAND_MAX;
    particles[i].vz = (double)rand() / RAND_MAX;
    particles[i].m = (double)rand() / RAND_MAX;
  }
}

void update_particles() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = particles[i].x - particles[j].x;
      double dy = particles[i].y - particles[j].y;
      double dz = particles[i].z - particles[j].z;
      double r2 = dx * dx + dy * dy + dz * dz;
      double r = sqrt(r2);
      double f = (particles[i].m * particles[j].m) / (r2 * r);
      particles[i].vx += f * dx / particles[i].m * dt;
      particles[i].vy += f * dy / particles[i].m * dt;
      particles[i].vz += f * dz / particles[i].m * dt;
      particles[j].vx -= f * dx / particles[j].m * dt;
      particles[j].vy -= f * dy / particles[j].m * dt;
      particles[j].vz -= f * dz / particles[j].m * dt;
    }
  }

  for (int i = 0; i < N; i++) {
    particles[i].x += particles[i].vx * dt;
    particles[i].y += particles[i].vy * dt;
    particles[i].z += particles[i].vz * dt;
  }
}

int main() {
  init_particles();

  for (int i = 0; i < 10000; i++) {
    update_particles();
  }

  return 0;
}