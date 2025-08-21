//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
  double mass;
  double x;
  double y;
  double z;
} particle_t;

int main() {
  // Define a bunch of particles
  particle_t particles[] = {
    {1e-3, 0, 0, 0},
    {2e-3, 1, 0, 0},
    {3e-3, 0, 1, 0},
    {4e-3, 1, 1, 0}
  };

  // Calculate the force between each pair of particles
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 4; j++) {
      double dx = particles[j].x - particles[i].x;
      double dy = particles[j].y - particles[i].y;
      double dz = particles[j].z - particles[i].z;

      double distance = sqrt(dx * dx + dy * dy + dz * dz);

      double force = G * particles[i].mass * particles[j].mass / distance;

      // Apply the force to each particle
      particles[i].x += force * dx / particles[i].mass;
      particles[i].y += force * dy / particles[i].mass;
      particles[i].z += force * dz / particles[i].mass;

      particles[j].x -= force * dx / particles[j].mass;
      particles[j].y -= force * dy / particles[j].mass;
      particles[j].z -= force * dz / particles[j].mass;
    }
  }

  // Print the positions of the particles
  for (int i = 0; i < 4; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i + 1, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}