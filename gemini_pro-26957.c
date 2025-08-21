//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#define G 6.674e-11 // Gravitational constant
#define dt 3600 // Time step in seconds
#define N 1000 // Number of time steps

typedef struct {
  double m; // Mass in kg
  double x; // Position in AU
  double y; // Position in AU
  double z; // Position in AU
  double vx; // Velocity in AU/s
  double vy; // Velocity in AU/s
  double vz; // Velocity in AU/s
} Body;

Body bodies[] = {
  {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
  {5.972e24, 0.387, 0, 0, 0, 12.22, 0}, // Mercury
  {7.348e22, 0.723, 0, 0, 0, 9.69, 0}, // Venus
  {5.972e24, 1, 0, 0, 0, 10.7, 0}, // Earth
  {6.417e23, 1.524, 0, 0, 0, 6.8, 0}, // Mars
  {1.898e27, 5.2, 0, 0, 0, 5.43, 0}, // Jupiter
  {5.685e26, 9.54, 0, 0, 0, 3.36, 0}, // Saturn
  {8.683e25, 19.2, 0, 0, 0, 1.79, 0}, // Uranus
  {1.024e26, 30.1, 0, 0, 0, 1.3, 0}  // Neptune
};

int main() {
  // Calculate the force on each body
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = bodies[i].x - bodies[j].x;
      double dy = bodies[i].y - bodies[j].y;
      double dz = bodies[i].z - bodies[j].z;
      double r = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * bodies[i].m * bodies[j].m / (r * r);
      bodies[i].vx -= f * dx / r * dt;
      bodies[i].vy -= f * dy / r * dt;
      bodies[i].vz -= f * dz / r * dt;
    }
    // Update the position and velocity of each body
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].z += bodies[i].vz * dt;
  }
  // Print the final positions of the planets 
  for (int i = 1; i < N; i++) {
    printf("%d %f %f %f\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
  }
  return 0;
}