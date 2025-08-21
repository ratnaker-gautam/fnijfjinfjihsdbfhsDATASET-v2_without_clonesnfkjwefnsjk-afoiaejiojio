//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: distributed
#include <stdio.h>
  #include <stdlib.h>
  #include <math.h>

  #define PI 3.14159265358979323846

  struct planet {
    double x, y, z;
    double mass;
    double vx, vy, vz;
  };

  void simulate_planets(struct planet *planets, int n) {
    for (int i = 0; i < n; i++) {
      double g = 6.67408e-11;
      double x = planets[i].x;
      double y = planets[i].y;
      double z = planets[i].z;
      double mass = planets[i].mass;
      double vx = planets[i].vx;
      double vy = planets[i].vy;
      double vz = planets[i].vz;

      for (int j = 0; j < n; j++) {
        if (i != j) {
          double dx = planets[j].x - x;
          double dy = planets[j].y - y;
          double dz = planets[j].z - z;
          double dist = sqrt(dx*dx + dy*dy + dz*dz);
          double force = g * mass * planets[j].mass / (dist*dist*dist);

          vx += force * dx / dist;
          vy += force * dy / dist;
          vz += force * dz / dist;
        }
      }

      planets[i].vx = vx;
      planets[i].vy = vy;
      planets[i].vz = vz;
    }
  }

  void print_planets(struct planet *planets, int n) {
    for (int i = 0; i < n; i++) {
      printf("Planet %d: (%f, %f, %f) (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
  }

  int main() {
    struct planet planets[] = {
      {0, 0, 0, 1.0, 0, 0, 0},
      {10, 0, 0, 1.0, 0, 0, 0},
      {0, 10, 0, 1.0, 0, 0, 0},
      {0, 0, 10, 1.0, 0, 0, 0},
      {10, 10, 0, 1.0, 0, 0, 0},
      {10, 0, 10, 1.0, 0, 0, 0},
      {0, 10, 10, 1.0, 0, 0, 0},
      {10, 10, 10, 1.0, 0, 0, 0}
    };

    int n = sizeof(planets) / sizeof(planets[0]);

    simulate_planets(planets, n);
    print_planets(planets, n);

    return 0;
  }