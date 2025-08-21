//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: real-life
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 / kg^2)
#define M_SUN 1.989e30 // Mass of the Sun (kg)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define M_MOON 7.349e22 // Mass of the Moon (kg)
#define AU 1.496e11 // Astronomical unit (m)
#define DAY 86400 // Number of seconds in a day

// Initialize the positions and velocities of the Sun, Earth, and Moon
double sun_x = 0;
double sun_y = 0;
double sun_z = 0;
double sun_vx = 0;
double sun_vy = 0;
double sun_vz = 0;

double earth_x = -1 * AU;
double earth_y = 0;
double earth_z = 0;
double earth_vx = 0;
double earth_vy = 29.783e3; // Earth's orbital velocity (m/s)
double earth_vz = 0;

double moon_x = -1 * AU - 3.844e8;
double moon_y = 0;
double moon_z = 0;
double moon_vx = 0;
double moon_vy = 26.63e3; // Moon's orbital velocity (m/s)
double moon_vz = 0;

// Initialize the time step
double dt = 86400; // 1 day

// Main simulation loop
int main() {
  // Open a file to store the data
  FILE *fp = fopen("solar_system.csv", "w");

  // Write the header to the file
  fprintf(fp, "Time,Sun X,Sun Y,Sun Z,Earth X,Earth Y,Earth Z,Moon X,Moon Y,Moon Z\n");

  // Loop until the end of the simulation
  for (double t = 0; t < 365 * DAY; t += dt) {
    // Calculate the forces on the Sun, Earth, and Moon
    double sun_force_x = 0;
    double sun_force_y = 0;
    double sun_force_z = 0;
    double earth_force_x = G * M_SUN * (earth_x - sun_x) / pow(sqrt(pow((earth_x - sun_x), 2) + pow((earth_y - sun_y), 2) + pow((earth_z - sun_z), 2)), 3);
    double earth_force_y = G * M_SUN * (earth_y - sun_y) / pow(sqrt(pow((earth_x - sun_x), 2) + pow((earth_y - sun_y), 2) + pow((earth_z - sun_z), 2)), 3);
    double earth_force_z = G * M_SUN * (earth_z - sun_z) / pow(sqrt(pow((earth_x - sun_x), 2) + pow((earth_y - sun_y), 2) + pow((earth_z - sun_z), 2)), 3);
    double moon_force_x = G * M_EARTH * (moon_x - earth_x) / pow(sqrt(pow((moon_x - earth_x), 2) + pow((moon_y - earth_y), 2) + pow((moon_z - earth_z), 2)), 3);
    double moon_force_y = G * M_EARTH * (moon_y - earth_y) / pow(sqrt(pow((moon_x - earth_x), 2) + pow((moon_y - earth_y), 2) + pow((moon_z - earth_z), 2)), 3);
    double moon_force_z = G * M_EARTH * (moon_z - earth_z) / pow(sqrt(pow((moon_x - earth_x), 2) + pow((moon_y - earth_y), 2) + pow((moon_z - earth_z), 2)), 3);

    // Update the velocities of the Sun, Earth, and Moon
    sun_vx += (sun_force_x / M_SUN) * dt;
    sun_vy += (sun_force_y / M_SUN) * dt;
    sun_vz += (sun_force_z / M_SUN) * dt;
    earth_vx += (earth_force_x / M_EARTH) * dt;
    earth_vy += (earth_force_y / M_EARTH) * dt;
    earth_vz += (earth_force_z / M_EARTH) * dt;
    moon_vx += (moon_force_x / M_MOON) * dt;
    moon_vy += (moon_force_y / M_MOON) * dt;
    moon_vz += (moon_force_z / M_MOON) * dt;

    // Update the positions of the Sun, Earth, and Moon
    sun_x += sun_vx * dt;
    sun_y += sun_vy * dt;
    sun_z += sun_vz * dt;
    earth_x += earth_vx * dt;
    earth_y += earth_vy * dt;
    earth_z += earth_vz * dt;
    moon_x += moon_vx * dt;
    moon_y += moon_vy * dt;
    moon_z += moon_vz * dt;

    // Write the data to the
    fprintf(fp, "%f,%f,%f,%f,%f,%f,%f,%f,%f,%f\n", t, sun_x, sun_y, sun_z, earth_x, earth_y, earth_z, moon_x, moon_y, moon_z);
  }

  // Close the file
  fclose(fp);

  return 0;
}