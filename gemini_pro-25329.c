//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: configurable
#include <math.h>
#include <stdio.h>
#define G 6.674e-11
#define M_SOLAR 1.99e30
#define TICKS_PER_YEAR 450000
#define AU 1.5e8
#define DAYS_PER_YEAR 360
#define MS_PER_TICK 100

typedef struct {
  double mass;
  double x, y, z;
  double vx, vy, vz;
} Planet;

void init_planets(Planet planets[]) {
  planets[0].mass = M_SOLAR;
  planets[0].x = 0;
  planets[0].y = 0;
  planets[0].z = 0;
  planets[1].mass = 5.97e24;
  planets[1].x = 58e6 * AU;
  planets[1].y = 0;
  planets[1].z = 0;
  planets[2].mass = 6.42e23;
  planets[2].x = 108e6 * AU;
  planets[2].y = 0;
  planets[2].z = 0;
}

double dist(Planet p1, Planet p2) {
  double dx = p1.x - p2.x;
  double dy = p1.y - p2.y;
  double dz = p1.z - p2.z;
  return sqrt(dx * dx + dy * dy + dz * dz);
}

void step_simulation(Planet planets[], int n, double dt) {
  for (int i = 0; i < n; i++) {
    double ax = 0, ay = 0, az = 0;
    for (int j = 0; j < n; j++) {
      if (i == j) continue;
      double ri = dist(planets[i], planets[j]);
      double f = G * planets[i].mass * planets[j].mass / (ri * ri);
      ax += f * (planets[j].x - planets[i].x) / ri;
      ay += f * (planets[j].y - planets[i].y) / ri;
      az += f * (planets[j].z - planets[i].z) / ri;
    }
    planets[i].vx += ax * dt;
    planets[i].vy += ay * dt;
    planets[i].vz += az * dt;
    planets[i].x += planets[i].vx * dt;
    planets[i].y += planets[i].vy * dt;
    planets[i].z += planets[i].vz * dt;
  }
}

void print_planets(Planet planets[], int n, int tick) {
  printf("Tick %d\n", tick);
  for (int i = 1; i < n; i++) {
    printf("Planet %d: %.2f AU (%.2f km)\n", i, planets[i].x / AU, planets[i].x / 100);
  }
  printf("\n");
}

int main() {
  const int N_PLANETS = 3;
  Planet planets[N_PLANETS];
  init_planets(planets);

  int n_ticks = TICKS_PER_YEAR;
  double dt = MS_PER_TICK / (1000 * 24 * 60 * 60);  // 100 ms per tick
  for (int i = 0; i < n_ticks; i++) {
    step_simulation(planets, N_PLANETS, dt);
    if (i % (TICKS_PER_YEAR / DAYS_PER_YEAR) == 0) {
      print_planets(planets, N_PLANETS, i);
    }
  }
  return 0;
}