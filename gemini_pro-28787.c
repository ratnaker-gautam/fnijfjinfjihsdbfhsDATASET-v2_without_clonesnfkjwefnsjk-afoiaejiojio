//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define dt 0.01f 
#define N 20
#define K 100.f

typedef struct {
  float x, y, z;
  float vx, vy, vz;
  float m;
} Particle;

int main() {
  srand(time(NULL));

  // Initialize particles
  Particle particles[N];
  for (int i = 0; i < N; i++) {
    particles[i].x = rand() / (float)RAND_MAX;
    particles[i].y = rand() / (float)RAND_MAX;
    particles[i].z = rand() / (float)RAND_MAX;
    particles[i].vx = rand() / (float)RAND_MAX;
    particles[i].vy = rand() / (float)RAND_MAX;
    particles[i].vz = rand() / (float)RAND_MAX;
    particles[i].m = 1.f;
  }

  // Run simulation
  for (int t = 0; t < 1000; t++) {
    // Calculate forces
    for (int i = 0; i < N; i++) {
      for (int j = i + 1; j < N; j++) {
        float dx = particles[i].x - particles[j].x;
        float dy = particles[i].y - particles[j].y;
        float dz = particles[i].z - particles[j].z;
        float r = sqrtf(dx * dx + dy * dy + dz * dz);
        float f = K * particles[i].m * particles[j].m / (r * r);
        particles[i].vx += f * dx / r * dt;
        particles[i].vy += f * dy / r * dt;
        particles[i].vz += f * dz / r * dt;
      }
    }

    // Update velocities and positions
    for (int i = 0; i < N; i++) {
      particles[i].vx += particles[i].vx * dt;
      particles[i].vy += particles[i].vy * dt;
      particles[i].vz += particles[i].vz * dt;
      particles[i].x += particles[i].vx * dt;
      particles[i].y += particles[i].vy * dt;
      particles[i].z += particles[i].vz * dt;
    }
  }

  // Print results
  for (int i = 0; i < N; i++) {
    printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
  }

  return 0;
}