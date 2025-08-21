//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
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

  int numParticles = 100;
  Particle particles[numParticles];

  // Initialize particles
  for (int i = 0; i < numParticles; i++) {
    particles[i].mass = rand() % 1000;
    particles[i].x = rand() % 1000;
    particles[i].y = rand() % 1000;
    particles[i].z = rand() % 1000;
    particles[i].vx = rand() % 1000;
    particles[i].vy = rand() % 1000;
    particles[i].vz = rand() % 1000;
  }

  // Calculate forces between particles
  for (int i = 0; i < numParticles; i++) {
    for (int j = 0; j < numParticles; j++) {
      if (i != j) {
        double dx = particles[i].x - particles[j].x;
        double dy = particles[i].y - particles[j].y;
        double dz = particles[i].z - particles[j].z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double force = G * particles[i].mass * particles[j].mass / distance;

        particles[i].vx += force * dx / particles[i].mass;
        particles[i].vy += force * dy / particles[i].mass;
        particles[i].vz += force * dz / particles[i].mass;
      }
    }
  }

  // Simulate motion of particles
  for (int t = 0; t < 1000; t++) {
    for (int i = 0; i < numParticles; i++) {
      particles[i].x += particles[i].vx * t / 1000.0;
      particles[i].y += particles[i].vy * t / 1000.0;
      particles[i].z += particles[i].vz * t / 1000.0;
    }
  }

  // Print final positions of particles
  for (int i = 0; i < numParticles; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}