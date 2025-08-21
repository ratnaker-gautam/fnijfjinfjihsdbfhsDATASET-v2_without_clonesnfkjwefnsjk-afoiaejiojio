//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complete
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

void calculate_forces(Particle *particle, Particle **particles) {
  for (int i = 0; i < 10; i++) {
    if (particle != particles[i]) {
      double dx = particles[i]->x - particle->x;
      double dy = particles[i]->y - particle->y;
      double dz = particles[i]->z - particle->z;

      double distance = sqrt(dx * dx + dy * dy + dz * dz);

      double force = G * particle->mass * particles[i]->mass / distance * distance;

      particle->ax += force * dx / particle->mass;
      particle->ay += force * dy / particle->mass;
      particle->az += force * dz / particle->mass;
    }
  }
}

int main() {
  Particle particles[10];

  for (int i = 0; i < 10; i++) {
    particles[i].mass = 1.0;
    particles[i].x = i * 2.0;
    particles[i].y = 0.0;
    particles[i].z = 0.0;
    particles[i].ax = 0.0;
    particles[i].ay = 0.0;
    particles[i].az = 0.0;
  }

  calculate_forces(particles, particles);

  for (int i = 0; i < 10; i++) {
    printf("Particle %d: x = %.2f, y = %.2f, z = %.2f, ax = %.2f, ay = %.2f, az = %.2f\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].ax, particles[i].ay, particles[i].az);
  }

  return 0;
}