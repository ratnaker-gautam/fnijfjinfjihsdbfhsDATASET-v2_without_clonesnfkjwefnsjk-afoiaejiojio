//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Astronomical Unit (AU) is the average distance from the Earth to the Sun, about 150 million kilometers.
#define AU 149597870.700

// Gravitational constant in AU^3 / (Solar Mass * day^2)
#define G 0.0002959122082855911

// Time step in days
#define DT 1

// Number of bodies in the simulation
#define N 8

// Mass of the Sun in Solar Masses
#define M_SUN 1.0

// Masses of the planets in Earth Masses
#define M_MERCURY 0.0553
#define M_VENUS 0.815
#define M_EARTH 1.0
#define M_MARS 0.107
#define M_JUPITER 317.8
#define M_SATURN 95.2
#define M_URANUS 14.6
#define M_NEPTUNE 17.1

// Initial positions and velocities of the bodies in AU and AU/day
double x[N] = {0, 0.387, 0.723, 1.0, 1.524, 5.203, 9.54, 19.22};
double y[N] = {0, 0, 0, 0, 0, 0, 0, 0};
double z[N] = {0, 0, 0, 0, 0, 0, 0, 0};
double vx[N] = {0, 0.00424, 0.0055, 0.0031, 0.0026, 0.0015, 0.0008, 0.0006};
double vy[N] = {0, 0.00518, 0.0037, 0.0023, 0.0013, 0.0014, 0.0002, 0.0002};
double vz[N] = {0, 0, 0, 0, 0, 0, 0, 0};

int main() {
  // Calculate the gravitational forces on each body
  double fx[N], fy[N], fz[N];
  for (int i = 0; i < N; i++) {
    fx[i] = 0;
    fy[i] = 0;
    fz[i] = 0;
    for (int j = i + 1; j < N; j++) {
      double dx = x[j] - x[i];
      double dy = y[j] - y[i];
      double dz = z[j] - z[i];
      double r3 = pow(dx * dx + dy * dy + dz * dz, 1.5);
      fx[i] += G * M_SUN * M_SUN * dx / r3;
      fy[i] += G * M_SUN * M_SUN * dy / r3;
      fz[i] += G * M_SUN * M_SUN * dz / r3;
    }
  }

  // Update the positions and velocities of the bodies
  for (int i = 0; i < N; i++) {
    x[i] += vx[i] * DT;
    y[i] += vy[i] * DT;
    z[i] += vz[i] * DT;
    vx[i] += fx[i] * DT / M_SUN;
    vy[i] += fy[i] * DT / M_SUN;
    vz[i] += fz[i] * DT / M_SUN;
  }

  // Print the positions of the bodies
  printf("Positions of the bodies after %d days:\n", DT);
  for (int i = 0; i < N; i++) {
    printf("Body %d: (%.2f, %.2f, %.2f) AU\n", i, x[i], y[i], z[i]);
  }

  return 0;
}