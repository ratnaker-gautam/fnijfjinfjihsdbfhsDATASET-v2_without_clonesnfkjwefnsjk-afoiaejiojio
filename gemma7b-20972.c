//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

CelestialObject objects[100];

void calculate_gravity(int i) {
    double total_force = 0.0;
    for (int j = 0; j < 100; j++) {
        if (i != j) {
            double dx = objects[i].x - objects[j].x;
            double dy = objects[i].y - objects[j].y;
            double dz = objects[i].z - objects[j].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * objects[i].mass * objects[j].mass / distance;
            total_force += force;
        }
    }
    objects[i].vx += total_force * objects[i].mass * 0.01;
    objects[i].vy += total_force * objects[i].mass * 0.01;
    objects[i].vz += total_force * objects[i].mass * 0.01;
}

int main() {
    for (int i = 0; i < 100; i++) {
        objects[i].mass = rand() % 1000;
        objects[i].x = rand() % 1000;
        objects[i].y = rand() % 1000;
        objects[i].z = rand() % 1000;
        objects[i].vx = rand() % 1000;
        objects[i].vy = rand() % 1000;
        objects[i].vz = rand() % 1000;
    }

    for (int i = 0; i < 100; i++) {
        calculate_gravity(i);
    }

    for (int i = 0; i < 100; i++) {
        printf("Object %d: mass %.2f, position (%.2f, %.2f, %.2f), velocity (%.2f, %.2f, %.2f)\n", i, objects[i].mass, objects[i].x, objects[i].y, objects[i].z, objects[i].vx, objects[i].vy, objects[i].vz);
    }

    return 0;
}