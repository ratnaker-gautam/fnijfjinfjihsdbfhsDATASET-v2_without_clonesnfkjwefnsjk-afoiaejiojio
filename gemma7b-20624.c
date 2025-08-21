//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define G 6.674e-11

typedef struct Celestial_Object {
  char name[20];
  double mass;
  double x;
  double y;
  double z;
  double vx;
  double vy;
  double vz;
} Celestial_Object;

int main() {
  Celestial_Object objects[] = {
    {"Sun", 1e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Earth", 5.97e24, 1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0},
    {"Moon", 7.34e22, 3.84e10, 0.0, 0.0, 0.0, 0.0, 0.0}
  };

  for (int i = 0; i < 3; i++) {
    double acceleration_x = 0.0;
    double acceleration_y = 0.0;
    double acceleration_z = 0.0;

    for (int j = 0; j < 3; j++) {
      if (i != j) {
        double dx = objects[j].x - objects[i].x;
        double dy = objects[j].y - objects[i].y;
        double dz = objects[j].z - objects[i].z;

        double distance = sqrt(dx * dx + dy * dy + dz * dz);

        double force = G * objects[j].mass * objects[i].mass / distance * distance;

        acceleration_x += force * dx / objects[i].mass;
        acceleration_y += force * dy / objects[i].mass;
        acceleration_z += force * dz / objects[i].mass;
      }
    }

    objects[i].vx += acceleration_x * 0.01;
    objects[i].vy += acceleration_y * 0.01;
    objects[i].vz += acceleration_z * 0.01;
  }

  printf("Objects' positions:\n");
  for (int i = 0; i < 3; i++) {
    printf("%s: (%f, %f, %f)\n", objects[i].name, objects[i].x, objects[i].y, objects[i].z);
  }

  printf("Objects' velocities:\n");
  for (int i = 0; i < 3; i++) {
    printf("%s: (%f, %f, %f)\n", objects[i].name, objects[i].vx, objects[i].vy, objects[i].vz);
  }

  return 0;
}