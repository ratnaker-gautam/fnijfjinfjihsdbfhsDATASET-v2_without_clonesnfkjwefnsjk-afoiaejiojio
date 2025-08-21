//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define DT 0.01
#define MAX_STEP 1000000

typedef struct {
  double x, y, z, vx, vy, vz, ax, ay, az, mass;
} Planet;

void init_planet(Planet *planet, double x, double y, double z, double vx, double vy, double vz, double mass) {
  planet->x = x;
  planet->y = y;
  planet->z = z;
  planet->vx = vx;
  planet->vy = vy;
  planet->vz = vz;
  planet->mass = mass;
}

void update_acceleration(Planet *planet, Planet *other) {
  double dx = other->x - planet->x;
  double dy = other->y - planet->y;
  double dz = other->z - planet->z;
  double r = sqrt(dx*dx + dy*dy + dz*dz);
  double f = G * planet->mass * other->mass / (r*r*r);
  planet->ax += dx*f;
  planet->ay += dy*f;
  planet->az += dz*f;
}

void update_velocity(Planet *planet, double dt) {
  planet->vx += planet->ax*dt;
  planet->vy += planet->ay*dt;
  planet->vz += planet->az*dt;
}

void update_position(Planet *planet, double dt) {
  planet->x += planet->vx*dt;
  planet->y += planet->vy*dt;
  planet->z += planet->vz*dt;
}

int main() {
  srand(time(NULL));

  Planet earth = {0, 0, 0, 0, 0, 0, 0, 5.972e24};
  Planet moon = {384400, 0, 0, 0, 0, 0, 0, 7.347e22};

  init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
  init_planet(&moon, 384400, 0, 0, 0, 0, 0, 7.347e22);

  for (int i = 0; i < MAX_STEP; i++) {
    update_acceleration(&earth, &moon);
    update_acceleration(&moon, &earth);
    update_velocity(&earth, DT);
    update_velocity(&moon, DT);
    update_position(&earth, DT);
    update_position(&moon, DT);
  }

  printf("Earth position: (%lf, %lf, %lf)\n", earth.x, earth.y, earth.z);
  printf("Moon position: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);

  return 0;
}