//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: lively
// Lively C Physics Simulation Example

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
const int NUM_PARTICLES = 100;
const double GRAVITY = 9.8;

// Structs
typedef struct {
  double x, y, z;
  double vx, vy, vz;
  double mass;
} Particle;

// Functions
void printParticle(Particle p) {
  printf("Particle at (%f, %f, %f) with velocity (%f, %f, %f) and mass %f\n", p.x, p.y, p.z, p.vx, p.vy, p.vz, p.mass);
}

void simulateParticles(Particle particles[], int numParticles) {
  for (int i = 0; i < numParticles; i++) {
    Particle p = particles[i];
    for (int j = i + 1; j < numParticles; j++) {
      Particle q = particles[j];
      double dx = q.x - p.x;
      double dy = q.y - p.y;
      double dz = q.z - p.z;
      double dist = sqrt(dx * dx + dy * dy + dz * dz);
      double force = (GRAVITY * p.mass * q.mass) / (dist * dist);
      p.vx += force * dx / p.mass;
      p.vy += force * dy / p.mass;
      p.vz += force * dz / p.mass;
      q.vx -= force * dx / q.mass;
      q.vy -= force * dy / q.mass;
      q.vz -= force * dz / q.mass;
    }
    p.x += p.vx;
    p.y += p.vy;
    p.z += p.vz;
  }
}

int main() {
  Particle particles[NUM_PARTICLES];
  for (int i = 0; i < NUM_PARTICLES; i++) {
    particles[i].x = (double)rand() / RAND_MAX;
    particles[i].y = (double)rand() / RAND_MAX;
    particles[i].z = (double)rand() / RAND_MAX;
    particles[i].vx = (double)rand() / RAND_MAX;
    particles[i].vy = (double)rand() / RAND_MAX;
    particles[i].vz = (double)rand() / RAND_MAX;
    particles[i].mass = (double)rand() / RAND_MAX;
  }
  simulateParticles(particles, NUM_PARTICLES);
  for (int i = 0; i < NUM_PARTICLES; i++) {
    printParticle(particles[i]);
  }
  return 0;
}