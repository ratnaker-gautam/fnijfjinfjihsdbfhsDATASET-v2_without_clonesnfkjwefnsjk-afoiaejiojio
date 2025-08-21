//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define dt 0.001 // Time step (seconds)
#define N 10 // Number of bodies

// Structure to represent a body in the solar system
typedef struct {
  double mass; // Mass (kilograms)
  double x; // Position (meters)
  double y; // Position (meters)
  double z; // Position (meters)
  double vx; // Velocity (meters/second)
  double vy; // Velocity (meters/second)
  double vz; // Velocity (meters/second)
} Body;

// Initialize the bodies in the solar system
Body bodies[] = {
  {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
  {5.972e24, 0, 0, -2.4e11, 0, 2.4e4, 0}, // Earth
  {7.348e22, 0, 0, -4.6e11, 0, 7.7e3, 0}, // Mars
  {2.4e24, 0, 0, -6.8e11, 0, 4.7e3, 0}, // Jupiter
  {6.4e23, 0, 0, -8.9e11, 0, 3.5e3, 0}, // Saturn
  {5.6e26, 0, 0, -1.3e12, 0, 2.2e3, 0}, // Uranus
  {8.6e25, 0, 0, -1.6e12, 0, 1.7e3, 0}, // Neptune
  {2.0e24, 0, 0, -2.7e12, 0, 1.3e3, 0}, // Pluto
  {1.5e23, 0, 0, 1.5e11, 0, -2.8e3, 0}, // Moon
  {2.2e21, 0, 0, 3.8e11, 0, -2.1e3, 0} // Phobos
};

// Compute the gravitational force between two bodies
void compute_force(Body *body1, Body *body2) {
  double dx = body2->x - body1->x;
  double dy = body2->y - body1->y;
  double dz = body2->z - body1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double force = G * body1->mass * body2->mass / (r * r);
  body1->vx += force * dx / r;
  body1->vy += force * dy / r;
  body1->vz += force * dz / r;
}

// Update the positions and velocities of the bodies
void update_bodies() {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      compute_force(&bodies[i], &bodies[j]);
    }
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].z += bodies[i].vz * dt;
  }
}

// Print the positions of the bodies
void print_bodies() {
  for (int i = 0; i < N; i++) {
    printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
  }
}

int main() {
  // Simulate the solar system for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    update_bodies();
  }

  // Print the final positions of the bodies
  print_bodies();

  return 0;
}