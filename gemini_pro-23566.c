//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define DT 0.001
#define N 10

struct planet {
  double m;  
  double x, y, z;  
  double vx, vy, vz;  
};

struct planet planets[N];

void init_planets() {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    planets[i].m = 1e24;  
    planets[i].x = rand() % 1000;
    planets[i].y = rand() % 1000;
    planets[i].z = rand() % 1000;
    planets[i].vx = (rand() % 100) * 0.001;
    planets[i].vy = (rand() % 100) * 0.001;
    planets[i].vz = (rand() % 100) * 0.001;
  }
}

void update_positions() {
  for (int i = 0; i < N; i++) {
    planets[i].x += planets[i].vx * DT;
    planets[i].y += planets[i].vy * DT;
    planets[i].z += planets[i].vz * DT;
  }
}

void update_velocities() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i == j) continue;
      double dx = planets[j].x - planets[i].x;
      double dy = planets[j].y - planets[i].y;
      double dz = planets[j].z - planets[i].z;
      double d = sqrt(dx * dx + dy * dy + dz * dz);
      double f = G * planets[i].m * planets[j].m / (d * d);
      planets[i].vx += f * dx / d * DT;
      planets[i].vy += f * dy / d * DT;
      planets[i].vz += f * dz / d * DT;
    }
  }
}

void print_planets() {
  for (int i = 0; i < N; i++) {
    printf("Planet %d: (%.2f, %.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
  }
}

int main() {
  init_planets();
  for (int i = 0; i < 10000; i++) {
    update_positions();
    update_velocities();
  }
  print_planets();
  return 0;
}