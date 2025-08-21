//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11 // Gravitational constant

// Structure to represent a celestial body
typedef struct {
  double mass; // Mass in kg
  double radius; // Radius in meters
  double x; // X-coordinate in meters
  double y; // Y-coordinate in meters
  double vx; // X-velocity in meters per second
  double vy; // Y-velocity in meters per second
} Body;

// Initialize the solar system
Body sun = { 1.989e30, 6.963e8, 0, 0, 0, 0 };
Body earth = { 5.972e24, 6.371e6, 1.5e11, 0, 0, 30000 };
Body moon = { 7.348e22, 1.737e6, 3.844e8, 0, 0, 1022 };

// Update the positions and velocities of the celestial bodies
void update(Body *bodies, int num_bodies, double dt) {
  for (int i = 0; i < num_bodies; i++) {
    // Calculate the force on the body
    double fx = 0, fy = 0;
    for (int j = 0; j < num_bodies; j++) {
      if (i == j) continue;

      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double r = sqrt(dx * dx + dy * dy);

      fx += G * bodies[i].mass * bodies[j].mass * dx / (r * r * r);
      fy += G * bodies[i].mass * bodies[j].mass * dy / (r * r * r);
    }

    // Update the body's position and velocity
    bodies[i].x += bodies[i].vx * dt;
    bodies[i].y += bodies[i].vy * dt;
    bodies[i].vx += fx * dt / bodies[i].mass;
    bodies[i].vy += fy * dt / bodies[i].mass;
  }
}

// Draw the solar system
void draw(Body *bodies, int num_bodies) {
  for (int i = 0; i < num_bodies; i++) {
    printf("%f %f\n", bodies[i].x, bodies[i].y);
  }
}

// Main function
int main() {
  // Initialize the simulation
  int num_bodies = 3;
  Body bodies[] = { sun, earth, moon };
  double dt = 3600; // Time step in seconds

  // Run the simulation for 1000 time steps
  for (int i = 0; i < 1000; i++) {
    // Update the positions and velocities of the celestial bodies
    update(bodies, num_bodies, dt);

    // Draw the solar system
    draw(bodies, num_bodies);
  }

  return 0;
}