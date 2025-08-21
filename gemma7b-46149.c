//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
  int mass;
  double x, y, z;
  double vx, vy, vz;
} Particle;

void calculate_force(Particle *particle1, Particle *particle2) {
  double dx = particle2->x - particle1->x;
  double dy = particle2->y - particle1->y;
  double dz = particle2->z - particle1->z;
  double distance = sqrt(dx * dx + dy * dy + dz * dz);
  double force = G * particle2->mass * particle1->mass / distance * distance;
  particle1->vx += force * dx / particle1->mass;
  particle1->vy += force * dy / particle1->mass;
  particle1->vz += force * dz / particle1->mass;
}

int main() {
  Particle particle1 = {
    .mass = 10,
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0
  };

  Particle particle2 = {
    .mass = 20,
    .x = 1,
    .y = 1,
    .z = 1,
    .vx = 0,
    .vy = 0,
    .vz = 0
  };

  for (int i = 0; i < 1000; i++) {
    calculate_force(&particle1, &particle2);
    particle1.x += particle1.vx * 0.01;
    particle1.y += particle1.vy * 0.01;
    particle1.z += particle1.vz * 0.01;
  }

  printf("Position of particle 1 after 1000 iterations: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);

  return 0;
}