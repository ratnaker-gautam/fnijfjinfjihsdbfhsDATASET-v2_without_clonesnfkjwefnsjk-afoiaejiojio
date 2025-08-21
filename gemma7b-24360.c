//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Particle;

int main() {
  Particle particles[100];
  for (int i = 0; i < 100; i++) {
    particles[i].mass = 1.0;
    particles[i].x = rand() % 1000;
    particles[i].y = rand() % 1000;
    particles[i].z = rand() % 1000;
    particles[i].vx = rand() % 10;
    particles[i].vy = rand() % 10;
    particles[i].vz = rand() % 10;
  }

  double dt = 0.01;
  int nsteps = 100000;

  for (int step = 0; step < nsteps; step++) {
    for (int i = 0; i < 100; i++) {
      double ax = 0.0;
      double ay = 0.0;
      double az = 0.0;

      for (int j = 0; j < 100; j++) {
        if (i != j) {
          double dx = particles[i].x - particles[j].x;
          double dy = particles[i].y - particles[j].y;
          double dz = particles[i].z - particles[j].z;

          double distance = sqrt(dx * dx + dy * dy + dz * dz);

          double force = G * particles[i].mass * particles[j].mass / distance * distance;

          ax += force * dx / particles[i].mass;
          ay += force * dy / particles[i].mass;
          az += force * dz / particles[i].mass;
        }
      }

      particles[i].vx += ax * dt;
      particles[i].vy += ay * dt;
      particles[i].vz += az * dt;

      particles[i].x += particles[i].vx * dt;
      particles[i].y += particles[i].vy * dt;
      particles[i].z += particles[i].vz * dt;
    }
  }

  return 0;
}