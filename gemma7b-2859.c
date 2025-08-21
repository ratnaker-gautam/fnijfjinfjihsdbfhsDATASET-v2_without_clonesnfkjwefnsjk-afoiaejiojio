//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialObject {
    char name[20];
    double mass;
    double x, y, z;
    double vx, vy, vz;
} CelestialObject;

CelestialObject objects[] = {
    {"Sun", 998000, 0, 0, 0, 0, 0},
    {"Mercury", 0.055, -5.8e11, 0, 0, 0, 30},
    {"Venus", 0.815, -2.5e11, 0, 0, 0, 24},
    {"Earth", 1, 0, 0, 0, 0, 16},
    {"Mars", 0.105, -1.6e11, 0, 0, 0, 12}
};

void update_positions(double dt) {
    for (int i = 0; i < 5; i++) {
        objects[i].x += objects[i].vx * dt;
        objects[i].y += objects[i].vy * dt;
        objects[i].z += objects[i].vz * dt;
    }
}

void update_accelerations(double dt) {
    for (int i = 0; i < 5; i++) {
        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double dx = objects[j].x - objects[i].x;
                double dy = objects[j].y - objects[i].y;
                double dz = objects[j].z - objects[i].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * objects[j].mass * objects[i].mass / distance * distance;
                ax += force * dx / objects[i].mass;
                ay += force * dy / objects[i].mass;
                az += force * dz / objects[i].mass;
            }
        }
        objects[i].vx += ax * dt;
        objects[i].vy += ay * dt;
        objects[i].vz += az * dt;
    }
}

int main() {
    double dt = 0.01;
    for (int t = 0; t < 1000; t++) {
        update_positions(dt);
        update_accelerations(dt);
    }

    for (int i = 0; i < 5; i++) {
        printf("%s: x = %.2f, y = %.2f, z = %.2f\n", objects[i].name, objects[i].x, objects[i].y, objects[i].z);
    }

    return 0;
}