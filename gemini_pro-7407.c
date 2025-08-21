//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 3600 // Time step (seconds)
#define N 10 // Number of bodies

// Body structure
typedef struct {
  double m; // Mass (kg)
  double x; // X-coordinate (m)
  double y; // Y-coordinate (m)
  double z; // Z-coordinate (m)
  double vx; // X-velocity (m/s)
  double vy; // Y-velocity (m/s)
  double vz; // Z-velocity (m/s)
} Body;

// Create a new body
Body* new_body(double m, double x, double y, double z, double vx, double vy, double vz) {
  Body* body = malloc(sizeof(Body));
  body->m = m;
  body->x = x;
  body->y = y;
  body->z = z;
  body->vx = vx;
  body->vy = vy;
  body->vz = vz;
  return body;
}

// Free a body
void free_body(Body* body) {
  free(body);
}

// Calculate the force between two bodies
void calculate_force(Body* body1, Body* body2) {
  double dx = body2->x - body1->x;
  double dy = body2->y - body1->y;
  double dz = body2->z - body1->z;
  double r = sqrt(dx * dx + dy * dy + dz * dz);
  double f = G * body1->m * body2->m / (r * r);
  body1->vx += f * dx / body1->m * DT;
  body1->vy += f * dy / body1->m * DT;
  body1->vz += f * dz / body1->m * DT;
  body2->vx -= f * dx / body2->m * DT;
  body2->vy -= f * dy / body2->m * DT;
  body2->vz -= f * dz / body2->m * DT;
}

// Update the positions and velocities of all bodies
void update_bodies(Body* bodies) {
  for (int i = 0; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      calculate_force(bodies + i, bodies + j);
    }
  }
  for (int i = 0; i < N; i++) {
    bodies[i].x += bodies[i].vx * DT;
    bodies[i].y += bodies[i].vy * DT;
    bodies[i].z += bodies[i].vz * DT;
  }
}

// Print the positions and velocities of all bodies
void print_bodies(Body* bodies) {
  for (int i = 0; i < N; i++) {
    printf("Body %d: (%.2f, %.2f, %.2f), (%.2f, %.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z, bodies[i].vx, bodies[i].vy, bodies[i].vz);
  }
}

// Main function
int main() {
  // Create the bodies
  Body* bodies[N] = {
    new_body(1.989e30, 0, 0, 0, 0, 0, 0), // Sun
    new_body(3.302e23, 5.79e10, 0, 0, 0, 30000, 0), // Mercury
    new_body(4.869e24, 1.082e11, 0, 0, 0, 24000, 0), // Venus
    new_body(5.972e24, 1.521e11, 0, 0, 0, 23000, 0), // Earth
    new_body(6.419e23, 2.279e11, 0, 0, 0, 20000, 0), // Mars
    new_body(1.899e27, 7.785e11, 0, 0, 0, 13000, 0), // Jupiter
    new_body(5.685e26, 1.433e12, 0, 0, 0, 9000, 0), // Saturn
    new_body(8.683e25, 2.872e12, 0, 0, 0, 6000, 0), // Uranus
    new_body(1.024e26, 4.495e12, 0, 0, 0, 5000, 0), // Neptune
    new_body(1.303e22, 6.006e12, 0, 0, 0, 4000, 0)  // Pluto
  };

  // Update the bodies for 10000 time steps
  for (int i = 0; i < 10000; i++) {
    update_bodies(bodies);
  }

  // Print the positions and velocities of all bodies
  print_bodies(bodies);

  // Free the bodies
  for (int i = 0; i < N; i++) {
    free_body(bodies[i]);
  }

  return 0;
}