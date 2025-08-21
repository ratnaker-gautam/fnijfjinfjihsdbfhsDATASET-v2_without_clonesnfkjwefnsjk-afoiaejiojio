//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define M_EARTH 5.972e24 // Mass of Earth
#define M_MOON 7.348e22 // Mass of Moon
#define TWO_PI 6.28318530718

// Structure representing a celestial body
typedef struct {
  double mass; // Mass in kg
  double x; // X-coordinate in meters
  double y; // Y-coordinate in meters
  double vx; // X-velocity in m/s
  double vy; // Y-velocity in m/s
} Body;

// Function to calculate the force between two bodies
void calculateForce(Body *body1, Body *body2) {
  double dx = body2->x - body1->x;
  double dy = body2->y - body1->y;
  double r = sqrt(dx * dx + dy * dy);

  // Calculate the force between the bodies
  double force = G * body1->mass * body2->mass / (r * r);

  // Calculate the direction of the force
  double theta = atan2(dy, dx);

  // Apply the force to the bodies
  body1->vx += force * cos(theta) / body1->mass;
  body1->vy += force * sin(theta) / body1->mass;
  body2->vx -= force * cos(theta) / body2->mass;
  body2->vy -= force * sin(theta) / body2->mass;
}

// Function to update the positions and velocities of the bodies
void updateBodies(Body *bodies, int numBodies, double dt) {
  // Calculate the forces between all pairs of bodies
  for (int i = 0; i < numBodies; i++) {
    for (int j = i + 1; j < numBodies; j++) {
      calculateForce(&bodies[i], &bodies[j]);
    }
  }

  // Update the positions and velocities of the bodies
  for (int i = 0; i < numBodies; i++) {
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
  }
}

// Function to calculate the kinetic energy of the system
double calculateKineticEnergy(Body *bodies, int numBodies) {
  double kineticEnergy = 0;

  for (int i = 0; i < numBodies; i++) {
    kineticEnergy += 0.5 * bodies[i].mass * (bodies[i].vx * bodies[i].vx + bodies[i].vy * bodies[i].vy);
  }

  return kineticEnergy;
}

// Function to calculate the potential energy of the system
double calculatePotentialEnergy(Body *bodies, int numBodies) {
  double potentialEnergy = 0;

  for (int i = 0; i < numBodies; i++) {
    for (int j = i + 1; j < numBodies; j++) {
      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double r = sqrt(dx * dx + dy * dy);

      potentialEnergy += -G * bodies[i].mass * bodies[j].mass / r;
    }
  }

  return potentialEnergy;
}

// Function to calculate the angular momentum of the system
double calculateAngularMomentum(Body *bodies, int numBodies) {
  double angularMomentum = 0;

  for (int i = 0; i < numBodies; i++) {
    angularMomentum += bodies[i].mass * (bodies[i].x * bodies[i].vy - bodies[i].y * bodies[i].vx);
  }

  return angularMomentum;
}

// Function to print the state of the system
void printState(Body *bodies, int numBodies, double t) {
  printf("t = %.2f\n", t);
  for (int i = 0; i < numBodies; i++) {
    printf("Body %d: (%.2f, %.2f) m/s (%.2f, %.2f) m/s\n", i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
  }
  printf("Kinetic energy: %.2f J\n", calculateKineticEnergy(bodies, numBodies));
  printf("Potential energy: %.2f J\n", calculatePotentialEnergy(bodies, numBodies));
  printf("Angular momentum: %.2f kg m^2/s\n\n", calculateAngularMomentum(bodies, numBodies));
}

// Main function
int main() {
  // Set up the initial conditions
  Body bodies[] = {
    {M_EARTH, 0, 0, 0, 0},
    {M_MOON, 3.844e8, 0, 0, 1200}
  };
  int numBodies = sizeof(bodies) / sizeof(Body);
  double t = 0;
  double dt = 3600; // Time step in seconds

  // Run the simulation
  while (t < 86400) {
    updateBodies(bodies, numBodies, dt);
    t += dt;
  }

  // Print the final state of the system
  printState(bodies, numBodies, t);

  return 0;
}