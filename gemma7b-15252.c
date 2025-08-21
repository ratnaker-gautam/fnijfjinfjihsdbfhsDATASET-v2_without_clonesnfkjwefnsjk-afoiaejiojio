//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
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

void calculate_force(Particle *particle, Particle *other_particle) {
  double dx = other_particle->x - particle->x;
  double dy = other_particle->y - particle->y;
  double dz = other_particle->z - particle->z;

  double distance = sqrt(dx * dx + dy * dy + dz * dz);

  double force = G * particle->mass * other_particle->mass / distance * distance;

  particle->vx += force * dx / particle->mass;
  particle->vy += force * dy / particle->mass;
  particle->vz += force * dz / particle->mass;
}

int main() {
  Particle particle1;
  particle1.mass = 10.0;
  particle1.x = 0.0;
  particle1.y = 0.0;
  particle1.z = 0.0;
  particle1.vx = 0.0;
  particle1.vy = 0.0;
  particle1.vz = 0.0;

  Particle particle2;
  particle2.mass = 20.0;
  particle2.x = 1.0;
  particle2.y = 0.0;
  particle2.z = 0.0;
  particle2.vx = 0.0;
  particle2.vy = 0.0;
  particle2.vz = 0.0;

  calculate_force(&particle1, &particle2);
  calculate_force(&particle2, &particle1);

  printf("Particle 1's position: (%.2f, %.2f, %.2f)\n", particle1.x, particle1.y, particle1.z);
  printf("Particle 1's velocity: (%.2f, %.2f, %.2f)\n", particle1.vx, particle1.vy, particle1.vz);

  printf("Particle 2's position: (%.2f, %.2f, %.2f)\n", particle2.x, particle2.y, particle2.z);
  printf("Particle 2's velocity: (%.2f, %.2f, %.2f)\n", particle2.vx, particle2.vy, particle2.vz);

  return 0;
}