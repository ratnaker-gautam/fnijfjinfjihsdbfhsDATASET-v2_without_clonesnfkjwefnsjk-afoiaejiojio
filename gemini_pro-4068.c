//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
  double m;
  char *name;
} Planet;

Planet planets[] = {
  {0, 0, 0, 0, 0, 0, 1.989e30, "Sun"},
  {5.79e10, 0, 0, 0, 30000, 0, 3.30e23, "Mercury"},
  {1.082e11, 0, 0, 0, 29780, 0, 4.86e24, "Venus"},
  {1.496e11, 0, 0, 0, 29780, 0, 5.97e24, "Earth"},
  {2.279e11, 0, 0, 0, 24130, 0, 6.42e23, "Mars"},
  {7.785e11, 0, 0, 0, 13070, 0, 1.899e27, "Jupiter"},
  {1.427e12, 0, 0, 0, 9670, 0, 5.685e26, "Saturn"},
  {2.871e12, 0, 0, 0, 6800, 0, 8.683e25, "Uranus"},
  {4.495e12, 0, 0, 0, 5430, 0, 1.024e26, "Neptune"},
  {5.913e12, 0, 0, 0, 4719, 0, 1.274e22, "Pluto"},
};

int main() {
  double dt = 600;
  double G = 6.674e-11;
  int i, j;

  for (i = 0; i < 100000; i++) {
    for (j = 0; j < 10; j++) {
      int k;
      for (k = 0; k < 10; k++) {
        if (j != k) {
          double dx = planets[j].x - planets[k].x;
          double dy = planets[j].y - planets[k].y;
          double dz = planets[j].z - planets[k].z;
          double r = sqrt(dx * dx + dy * dy + dz * dz);
          double force = G * planets[j].m * planets[k].m / (r * r);
          planets[j].vx += force * dx / r * dt;
          planets[j].vy += force * dy / r * dt;
          planets[j].vz += force * dz / r * dt;
        }
      }
    }

    for (j = 0; j < 10; j++) {
      planets[j].x += planets[j].vx * dt;
      planets[j].y += planets[j].vy * dt;
      planets[j].z += planets[j].vz * dt;
    }
  }

  for (j = 0; j < 10; j++) {
    printf("%s: (%.2f, %.2f, %.2f)\n", planets[j].name, planets[j].x, planets[j].y, planets[j].z);
  }

  return 0;
}