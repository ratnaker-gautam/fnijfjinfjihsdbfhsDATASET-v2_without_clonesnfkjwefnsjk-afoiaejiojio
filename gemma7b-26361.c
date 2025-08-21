//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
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

  double time = 0.0;
  while (time < 10.0) {
    for (int i = 0; i < 100; i++) {
      double acceleration[3] = {0.0, 0.0, 0.0};
      for (int j = 0; j < 100; j++) {
        if (i != j) {
          double dx = particles[i].x - particles[j].x;
          double dy = particles[i].y - particles[j].y;
          double dz = particles[i].z - particles[j].z;
          double distance = sqrt(dx * dx + dy * dy + dz * dz);
          double force = G * particles[i].mass * particles[j].mass / distance * distance;
          acceleration[0] += force * dx / particles[i].mass;
          acceleration[1] += force * dy / particles[i].mass;
          acceleration[2] += force * dz / particles[i].mass;
        }
      }

      particles[i].vx += acceleration[0] * time;
      particles[i].vy += acceleration[1] * time;
      particles[i].vz += acceleration[2] * time;

      particles[i].x += particles[i].vx * time;
      particles[i].y += particles[i].vy * time;
      particles[i].z += particles[i].vz * time;
    }

    time += 0.1;
  }

  return 0;
}