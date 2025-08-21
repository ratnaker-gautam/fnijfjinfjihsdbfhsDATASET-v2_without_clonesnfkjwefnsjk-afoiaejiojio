//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)

typedef struct {
  double mass; // Mass (kg)
  double radius; // Radius (m)
  double position[3]; // Position (m)
  double velocity[3]; // Velocity (m/s)
} Body;

Body bodies[] = {
  {1.989e30, 6.957e8, {0, 0, 0}, {0, 0, 0}}, // Sun
  {5.972e24, 6.371e6, {0, 0, 1.496e11}, {0, 30000, 0}}, // Earth
  {0.6417e24, 3.396e6, {0, 0, 4.498e11}, {0, 24000, 0}}, // Mars
  {1.899e27, 6.991e8, {0, 0, -2.279e11}, {0, -23000, 0}}, // Jupiter
  {5.685e26, 6.027e8, {0, 0, -7.785e11}, {0, -13000, 0}}, // Saturn
  {8.683e25, 2.536e8, {0, 0, -1.433e12}, {0, -9000, 0}}, // Uranus
  {1.024e26, 2.476e8, {0, 0, -2.872e12}, {0, -6800, 0}}, // Neptune
};

int main() {
  const double dt = 3600; // Time step (s)
  const int nbodies = sizeof(bodies) / sizeof(Body);

  // Initialize the simulation
  double t = 0; // Time (s)
  for (int i = 0; i < nbodies; i++) {
    bodies[i].position[0] += dt * bodies[i].velocity[0];
    bodies[i].position[1] += dt * bodies[i].velocity[1];
    bodies[i].position[2] += dt * bodies[i].velocity[2];
  }

  // Main simulation loop
  while (t < 1e8) { // Simulation time (s)
    // Calculate the forces between all pairs of bodies
    double forces[nbodies][nbodies][3];
    for (int i = 0; i < nbodies; i++) {
      for (int j = i + 1; j < nbodies; j++) {
        // Calculate the distance between the bodies
        double dx = bodies[i].position[0] - bodies[j].position[0];
        double dy = bodies[i].position[1] - bodies[j].position[1];
        double dz = bodies[i].position[2] - bodies[j].position[2];
        double r = sqrt(dx * dx + dy * dy + dz * dz);

        // Calculate the force between the bodies
        double f = G * bodies[i].mass * bodies[j].mass / (r * r);

        // Calculate the direction of the force
        double fx = f * dx / r;
        double fy = f * dy / r;
        double fz = f * dz / r;

        // Add the force to the forces array
        forces[i][j][0] = fx;
        forces[i][j][1] = fy;
        forces[i][j][2] = fz;
        forces[j][i][0] = -fx;
        forces[j][i][1] = -fy;
        forces[j][i][2] = -fz;
      }
    }

    // Update the velocities and positions of the bodies
    for (int i = 0; i < nbodies; i++) {
      for (int j = 0; j < nbodies; j++) {
        // Update the velocity of body i due to the force from body j
        bodies[i].velocity[0] += dt * forces[i][j][0] / bodies[i].mass;
        bodies[i].velocity[1] += dt * forces[i][j][1] / bodies[i].mass;
        bodies[i].velocity[2] += dt * forces[i][j][2] / bodies[i].mass;

        // Update the position of body i
        bodies[i].position[0] += dt * bodies[i].velocity[0];
        bodies[i].position[1] += dt * bodies[i].velocity[1];
        bodies[i].position[2] += dt * bodies[i].velocity[2];
      }
    }

    // Update the time
    t += dt;

    // Print the positions of the bodies
    printf("%f\n", t);
    for (int i = 0; i < nbodies; i++) {
      printf("%f %f %f\n", bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
    }
    printf("\n");
  }

  return 0;
}