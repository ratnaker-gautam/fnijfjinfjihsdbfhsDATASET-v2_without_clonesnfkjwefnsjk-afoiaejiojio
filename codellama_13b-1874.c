//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359
#define G 6.67408e-11
#define AU 149597890

typedef struct {
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

void update_position(Planet *planet, double dt) {
  planet->x += planet->vx * dt;
  planet->y += planet->vy * dt;
  planet->z += planet->vz * dt;
}

void update_velocity(Planet *planet, Planet *other_planet, double dt) {
  double dx = other_planet->x - planet->x;
  double dy = other_planet->y - planet->y;
  double dz = other_planet->z - planet->z;
  double dist = sqrt(dx * dx + dy * dy + dz * dz);
  double F = G * planet->mass * other_planet->mass / dist;
  double ax = F * dx / dist / dist;
  double ay = F * dy / dist / dist;
  double az = F * dz / dist / dist;
  planet->vx += ax * dt;
  planet->vy += ay * dt;
  planet->vz += az * dt;
}

int main() {
  Planet planets[3];
  planets[0].mass = 1.0;
  planets[0].x = 0.0;
  planets[0].y = 0.0;
  planets[0].z = 0.0;
  planets[0].vx = 0.0;
  planets[0].vy = 0.0;
  planets[0].vz = 0.0;
  planets[1].mass = 0.1;
  planets[1].x = 1.0;
  planets[1].y = 0.0;
  planets[1].z = 0.0;
  planets[1].vx = 0.0;
  planets[1].vy = 0.0;
  planets[1].vz = 0.0;
  planets[2].mass = 0.01;
  planets[2].x = 2.0;
  planets[2].y = 0.0;
  planets[2].z = 0.0;
  planets[2].vx = 0.0;
  planets[2].vy = 0.0;
  planets[2].vz = 0.0;
  double dt = 0.01;
  for (int i = 0; i < 10000; i++) {
    for (int j = 0; j < 3; j++) {
      update_position(&planets[j], dt);
      for (int k = 0; k < 3; k++) {
        if (j != k) {
          update_velocity(&planets[j], &planets[k], dt);
        }
      }
    }
  }
  printf("Planet 0: %.3f, %.3f, %.3f\n", planets[0].x, planets[0].y, planets[0].z);
  printf("Planet 1: %.3f, %.3f, %.3f\n", planets[1].x, planets[1].y, planets[1].z);
  printf("Planet 2: %.3f, %.3f, %.3f\n", planets[2].x, planets[2].y, planets[2].z);
  return 0;
}