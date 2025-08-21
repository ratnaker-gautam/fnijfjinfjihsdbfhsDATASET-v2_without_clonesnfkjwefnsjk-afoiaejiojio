//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define DT 3600.0 // Timestep (s)
#define N 10000 // Number of bodies
#define M_SUN 1.9891e30 // Mass of the Sun (kg)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define M_MOON 7.348e22 // Mass of the Moon (kg)

typedef struct {
    double m; // Mass (kg)
    double x; // x-coordinate (m)
    double y; // y-coordinate (m)
    double z; // z-coordinate (m)
    double vx; // x-velocity (m/s)
    double vy; // y-velocity (m/s)
    double vz; // z-velocity (m/s)
} Body;

Body bodies[N];

void initialize() {
    bodies[0] = (Body) {M_SUN, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    bodies[1] = (Body) {M_EARTH, 1.5e11, 0.0, 0.0, 0.0, 30000.0, 0.0};
    bodies[2] = (Body) {M_MOON, 3.844e8, 0.0, 0.0, 0.0, 0.0, 1000.0};
}

void calculateForces() {
  for (int i = 1; i < N; i++) {
    for (int j = i + 1; j < N; j++) {
      double dx = bodies[j].x - bodies[i].x;
      double dy = bodies[j].y - bodies[i].y;
      double dz = bodies[j].z - bodies[i].z;

      double r = sqrt(dx * dx + dy * dy + dz * dz);

      double f = G * bodies[i].m * bodies[j].m / (r * r);

      double fx = f * dx / r;
      double fy = f * dy / r;
      double fz = f * dz / r;

      bodies[i].vx += fx * DT / bodies[i].m;
      bodies[i].vy += fy * DT / bodies[i].m;
      bodies[i].vz += fz * DT / bodies[i].m;

      bodies[j].vx -= fx * DT / bodies[j].m;
      bodies[j].vy -= fy * DT / bodies[j].m;
      bodies[j].vz -= fz * DT / bodies[j].m;
    }
  }
}

void updatePositions() {
  for (int i = 0; i < N; i++) {
    bodies[i].x += bodies[i].vx * DT;
    bodies[i].y += bodies[i].vy * DT;
    bodies[i].z += bodies[i].vz * DT;
  }
}

void printBodies() {
  for (int i = 0; i < N; i++) {
    printf("%d %lf %lf %lf\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
  }
}

int main() {
  initialize();

  for (int i = 0; i < 100000; i++) {
    calculateForces();
    updatePositions();
  }

  printBodies();

  return 0;
}