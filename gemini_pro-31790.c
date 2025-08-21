//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100000

typedef struct {
  double x, y, z;
} point;

typedef struct {
  double m, x, y, z, vx, vy, vz;
} particle;

int main() {
  particle particles[N];

  // Initialize particles
  for (int i = 0; i < N; i++) {
    particles[i].m = 1.0;
    particles[i].x = (double)rand() / RAND_MAX;
    particles[i].y = (double)rand() / RAND_MAX;
    particles[i].z = (double)rand() / RAND_MAX;
    particles[i].vx = 0.0;
    particles[i].vy = 0.0;
    particles[i].vz = 0.0;
  }

  // Simulate physics
  for (int t = 0; t < 1000; t++) {
    // Calculate forces
    for (int i = 0; i < N; i++) {
      for (int j = i + 1; j < N; j++) {
        double dx = particles[j].x - particles[i].x;
        double dy = particles[j].y - particles[i].y;
        double dz = particles[j].z - particles[i].z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = 1.0 / (r * r);
        particles[i].vx -= f * dx;
        particles[i].vy -= f * dy;
        particles[i].vz -= f * dz;
        particles[j].vx += f * dx;
        particles[j].vy += f * dy;
        particles[j].vz += f * dz;
      }
    }

    // Update positions
    for (int i = 0; i < N; i++) {
      particles[i].x += particles[i].vx;
      particles[i].y += particles[i].vy;
      particles[i].z += particles[i].vz;
    }
  }

  // Calculate statistics
  double mean_x = 0.0;
  double mean_y = 0.0;
  double mean_z = 0.0;
  double std_dev_x = 0.0;
  double std_dev_y = 0.0;
  double std_dev_z = 0.0;
  for (int i = 0; i < N; i++) {
    mean_x += particles[i].x;
    mean_y += particles[i].y;
    mean_z += particles[i].z;
  }
  mean_x /= N;
  mean_y /= N;
  mean_z /= N;
  for (int i = 0; i < N; i++) {
    std_dev_x += (particles[i].x - mean_x) * (particles[i].x - mean_x);
    std_dev_y += (particles[i].y - mean_y) * (particles[i].y - mean_y);
    std_dev_z += (particles[i].z - mean_z) * (particles[i].z - mean_z);
  }
  std_dev_x = sqrt(std_dev_x / N);
  std_dev_y = sqrt(std_dev_y / N);
  std_dev_z = sqrt(std_dev_z / N);

  // Print statistics
  printf("Mean x: %f\n", mean_x);
  printf("Mean y: %f\n", mean_y);
  printf("Mean z: %f\n", mean_z);
  printf("Standard deviation x: %f\n", std_dev_x);
  printf("Standard deviation y: %f\n", std_dev_y);
  printf("Standard deviation z: %f\n", std_dev_z);

  return 0;
}