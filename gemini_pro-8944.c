//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the masses of the planets in Earth masses
#define MASS_SUN 332946
#define MASS_MERCURY 0.0553
#define MASS_VENUS 0.815
#define MASS_EARTH 1.0
#define MASS_MARS 0.107
#define MASS_JUPITER 317.8
#define MASS_SATURN 95.15
#define MASS_URANUS 14.54
#define MASS_NEPTUNE 17.14

// Define the gravitational constant
#define G 6.674e-11

// Define the time step
#define DT 1000

// Define the number of time steps
#define NSTEPS 10000

// Define the initial positions and velocities of the planets
double positions[9][3] = {
  {0, 0, 0}, // Sun
  {0.387, 0, 0}, // Mercury
  {0.723, 0, 0}, // Venus
  {1.0, 0, 0}, // Earth
  {1.524, 0, 0}, // Mars
  {5.203, 0, 0}, // Jupiter
  {9.537, 0, 0}, // Saturn
  {19.18, 0, 0}, // Uranus
  {30.06, 0, 0} // Neptune
};

double velocities[9][3] = {
  {0, 0, 0}, // Sun
  {0, 12.44, 0}, // Mercury
  {0, 7.28, 0}, // Venus
  {0, 6.28, 0}, // Earth
  {0, 5.05, 0}, // Mars
  {0, 1.31, 0}, // Jupiter
  {0, 0.97, 0}, // Saturn
  {0, 0.68, 0}, // Uranus
  {0, 0.54, 0} // Neptune
};

// Calculate the gravitational force between two planets
void calculate_force(double *f, double m1, double m2, double *r) {
  double r_mag = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
  double f_mag = G * m1 * m2 / (r_mag * r_mag);
  f[0] = f_mag * r[0] / r_mag;
  f[1] = f_mag * r[1] / r_mag;
  f[2] = f_mag * r[2] / r_mag;
}

// Update the positions and velocities of the planets
void update_positions_and_velocities() {
  for (int i = 0; i < 9; i++) {
    // Calculate the net force on the planet
    double f[3] = {0, 0, 0};
    for (int j = 0; j < 9; j++) {
      if (i == j) continue;
      double r[3] = {positions[j][0] - positions[i][0], positions[j][1] - positions[i][1], positions[j][2] - positions[i][2]};
      calculate_force(f, MASS_SUN, MASS_MERCURY, r);
      calculate_force(f, MASS_SUN, MASS_VENUS, r);
      calculate_force(f, MASS_SUN, MASS_EARTH, r);
      calculate_force(f, MASS_SUN, MASS_MARS, r);
      calculate_force(f, MASS_SUN, MASS_JUPITER, r);
      calculate_force(f, MASS_SUN, MASS_SATURN, r);
      calculate_force(f, MASS_SUN, MASS_URANUS, r);
      calculate_force(f, MASS_SUN, MASS_NEPTUNE, r);
    }

    // Update the velocity of the planet
    velocities[i][0] += f[0] * DT / MASS_SUN;
    velocities[i][1] += f[1] * DT / MASS_SUN;
    velocities[i][2] += f[2] * DT / MASS_SUN;

    // Update the position of the planet
    positions[i][0] += velocities[i][0] * DT;
    positions[i][1] += velocities[i][1] * DT;
    positions[i][2] += velocities[i][2] * DT;
  }
}

// Print the positions of the planets
void print_positions() {
  for (int i = 0; i < 9; i++) {
    printf("%f %f %f\n", positions[i][0], positions[i][1], positions[i][2]);
  }
}

// Main function
int main() {
  // Update the positions and velocities of the planets for NSTEPS time steps
  for (int i = 0; i < NSTEPS; i++) {
    update_positions_and_velocities();
  }

  // Print the positions of the planets
  print_positions();

  return 0;
}