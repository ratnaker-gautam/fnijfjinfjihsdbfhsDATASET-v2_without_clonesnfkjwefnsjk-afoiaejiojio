//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialObject;

CelestialObject objects[100];

void calculateGravity(int i) {
    double force, acc;
    for (int j = 0; j < 100; j++) {
        if (i != j) {
            double dx = objects[i].x - objects[j].x;
            double dy = objects[i].y - objects[j].y;
            double dz = objects[i].z - objects[j].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            force = G * objects[i].mass * objects[j].mass / distance * distance;
            acc = force / objects[j].mass;
            objects[j].vx += acc * dx / distance;
            objects[j].vy += acc * dy / distance;
            objects[j].vz += acc * dz / distance;
        }
    }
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

    for (int t = 0; t < 1000; t++) {
        calculateGravity(t);
    }

    for (int i = 0; i < 100; i++) {
        printf("%s: (%f, %f, %f) velocity: (%f, %f, %f)\n", objects[i].name, objects[i].x, objects[i].y, objects[i].z, objects[i].vx, objects[i].vy, objects[i].vz);
    }

    return 0;
}