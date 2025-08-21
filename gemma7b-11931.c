//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Planet {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Planet;

void calculate_gravity(Planet *planet, Planet *other_planet) {
  double dx = other_planet->x - planet->x;
  double dy = other_planet->y - planet->y;
  double dz = other_planet->z - planet->z;

  double distance = sqrt(dx * dx + dy * dy + dz * dz);

  double force = G * planet->mass * other_planet->mass / distance * distance;

  planet->vx += force * dx / planet->mass;
  planet->vy += force * dy / planet->mass;
  planet->vz += force * dz / planet->mass;
}

int main() {
  Planet planet1 = {"Sun", 1e30, 0, 0, 0, 0, 0, 0};
  Planet planet2 = {"Earth", 5.972e24, 1.518e11, 0, 0, 0, 0, 0};

  while (1) {
    calculate_gravity(&planet1, &planet2);
    calculate_gravity(&planet2, &planet1);

    planet1.x += planet1.vx * 0.01;
    planet1.y += planet1.vy * 0.01;
    planet1.z += planet1.vz * 0.01;

    planet2.x += planet2.vx * 0.01;
    planet2.y += planet2.vy * 0.01;
    planet2.z += planet2.vz * 0.01;

    printf("Planet 1: (%f, %f, %f)\n", planet1.x, planet1.y, planet1.z);
    printf("Planet 2: (%f, %f, %f)\n", planet2.x, planet2.y, planet2.z);

    sleep(1);
  }

  return 0;
}