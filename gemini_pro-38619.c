//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define the mass of the sun and the earth
#define SUN_MASS 1.989e30 // kg
#define EARTH_MASS 5.972e24 // kg

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step and the number of time steps
#define DT 3600 // s
#define NUM_STEPS 10000

// Define the initial positions and velocities of the sun and the earth
double sun_pos[3] = {0, 0, 0}; // m
double sun_vel[3] = {0, 0, 0}; // m/s
double earth_pos[3] = {1.5e11, 0, 0}; // m
double earth_vel[3] = {0, 30000, 0}; // m/s

// Define the function to calculate the acceleration of a body due to gravity
void calculate_acceleration(double *pos, double *vel, double *acc, double mass_1, double mass_2) {
  // Calculate the distance between the two bodies
  double dx = pos[0] - pos[3];
  double dy = pos[1] - pos[4];
  double dz = pos[2] - pos[5];
  double r = sqrt(dx*dx + dy*dy + dz*dz);

  // Calculate the gravitational force between the two bodies
  double f = G * mass_1 * mass_2 / (r*r);

  // Calculate the acceleration due to gravity
  acc[0] = f * dx / r;
  acc[1] = f * dy / r;
  acc[2] = f * dz / r;
}

// Define the function to update the positions and velocities of the bodies
void update_positions_and_velocities() {
  // Calculate the acceleration of the sun and the earth
  double sun_acc[3];
  double earth_acc[3];
  calculate_acceleration(sun_pos, earth_pos, sun_acc, SUN_MASS, EARTH_MASS);
  calculate_acceleration(earth_pos, sun_pos, earth_acc, EARTH_MASS, SUN_MASS);

  // Update the positions and velocities of the sun and the earth
  for (int i = 0; i < 3; i++) {
    sun_pos[i] += sun_vel[i] * DT + 0.5 * sun_acc[i] * DT * DT;
    sun_vel[i] += sun_acc[i] * DT;
    earth_pos[i] += earth_vel[i] * DT + 0.5 * earth_acc[i] * DT * DT;
    earth_vel[i] += earth_acc[i] * DT;
  }
}

int main() {
  // Open a file to store the positions of the sun and the earth
  FILE *fp = fopen("positions.txt", "w");

  // Write the initial positions of the sun and the earth to the file
  fprintf(fp, "%lf %lf %lf\n", sun_pos[0], sun_pos[1], sun_pos[2]);
  fprintf(fp, "%lf %lf %lf\n", earth_pos[0], earth_pos[1], earth_pos[2]);

  // Update the positions and velocities of the sun and the earth for each time step
  for (int i = 0; i < NUM_STEPS; i++) {
    update_positions_and_velocities();

    // Write the positions of the sun and the earth to the file
    fprintf(fp, "%lf %lf %lf\n", sun_pos[0], sun_pos[1], sun_pos[2]);
    fprintf(fp, "%lf %lf %lf\n", earth_pos[0], earth_pos[1], earth_pos[2]);
  }

  // Close the file
  fclose(fp);

  return 0;
}