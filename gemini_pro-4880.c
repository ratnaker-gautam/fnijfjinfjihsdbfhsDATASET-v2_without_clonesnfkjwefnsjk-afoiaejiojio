//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of each body
#define MASS_EARTH 5.972e24 // kg
#define MASS_MOON 7.348e22 // kg

// Define the gravitational constant
#define G 6.674e-11 // N (m/kg)^2

// Define the time step
#define DT 1.0 // s

// Define the number of bodies
#define NBODIES 2

// Define the body structure
typedef struct {
  double mass; // kg
  double x;    // m
  double y;    // m
  double z;    // m
  double vx;   // m/s
  double vy;   // m/s
  double vz;   // m/s
} Body;

// Create an array of bodies
Body bodies[NBODIES];

// Initialize the bodies
void init_bodies() {
  // Earth
  bodies[0].mass = MASS_EARTH;
  bodies[0].x = 0.0;
  bodies[0].y = 0.0;
  bodies[0].z = 0.0;
  bodies[0].vx = 0.0;
  bodies[0].vy = 0.0;
  bodies[0].vz = 0.0;

  // Moon
  bodies[1].mass = MASS_MOON;
  bodies[1].x = 3.844e8; // m
  bodies[1].y = 0.0;
  bodies[1].z = 0.0;
  bodies[1].vx = 0.0;
  bodies[1].vy = 1022.0; // m/s
  bodies[1].vz = 0.0;
}

// Calculate the acceleration on a body due to the other bodies
void calc_acceleration(Body *body) {
  double ax = 0.0;
  double ay = 0.0;
  double az = 0.0;
  
  for (int i = 0; i < NBODIES; i++) {
    if (body == &bodies[i]) {
      continue;
    }
    
    double dx = body->x - bodies[i].x;
    double dy = body->y - bodies[i].y;
    double dz = body->z - bodies[i].z;
    
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    
    ax += G * bodies[i].mass * dx / pow(r, 3);
    ay += G * bodies[i].mass * dy / pow(r, 3);
    az += G * bodies[i].mass * dz / pow(r, 3);
  }
  
  body->vx += ax * DT;
  body->vy += ay * DT;
  body->vz += az * DT;
}

// Update the position of a body
void update_position(Body *body) {
  body->x += body->vx * DT;
  body->y += body->vy * DT;
  body->z += body->vz * DT;
}

// Main function
int main() {
  // Initialize the bodies
  init_bodies();

  // Run the simulation
  for (int i = 0; i < 10000; i++) {
    // Calculate the acceleration on each body
    for (int j = 0; j < NBODIES; j++) {
      calc_acceleration(&bodies[j]);
    }
    
    // Update the position of each body
    for (int j = 0; j < NBODIES; j++) {
      update_position(&bodies[j]);
    }
  }

  // Print the final positions of the bodies
  for (int i = 0; i < NBODIES; i++) {
    printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
  }

  return 0;
}