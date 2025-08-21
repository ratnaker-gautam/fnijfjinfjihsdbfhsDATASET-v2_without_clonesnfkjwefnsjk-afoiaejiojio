//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
  double mass;
  double x;
  double y;
  double z;
  double ax;
  double ay;
  double az;
} Particle;

int main() {
  int numParticles = 10;
  Particle particles[numParticles];

  // Initialize particle properties
  for (int i = 0; i < numParticles; i++) {
    particles[i].mass = 1.0;
    particles[i].x = i * 2.0;
    particles[i].y = 0.0;
    particles[i].z = 0.0;
    particles[i].ax = 0.0;
    particles[i].ay = -1.0;
    particles[i].az = 0.0;
  }

  // Calculate gravitational forces
  for (int i = 0; i < numParticles; i++) {
    for (int j = 0; j < numParticles; j++) {
      if (i != j) {
        double dx = particles[j].x - particles[i].x;
        double dy = particles[j].y - particles[i].y;
        double dz = particles[j].z - particles[i].z;
        double distance = sqrt(dx * dx + dy * dy + dz * dz);
        double force = G * particles[i].mass * particles[j].mass / distance * distance;
        particles[i].ax += force * dx / particles[i].mass;
        particles[i].ay += force * dy / particles[i].mass;
        particles[i].az += force * dz / particles[i].mass;
      }
    }
  }

  // Update particle positions and velocities
  for (int i = 0; i < numParticles; i++) {
    particles[i].x += particles[i].ax * 0.1;
    particles[i].y += particles[i].ay * 0.1;
    particles[i].z += particles[i].az * 0.1;
  }

  // Print particle positions
  for (int i = 0; i < numParticles; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}