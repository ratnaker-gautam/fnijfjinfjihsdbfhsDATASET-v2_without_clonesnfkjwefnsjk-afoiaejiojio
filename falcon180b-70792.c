//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3;

typedef struct {
    Vector3 position;
    Vector3 velocity;
    Vector3 acceleration;
} Drone;

void init_drone(Drone *d, double x, double y, double z, double vx, double vy, double vz) {
    d->position.x = x;
    d->position.y = y;
    d->position.z = z;
    d->velocity.x = vx;
    d->velocity.y = vy;
    d->velocity.z = vz;
    d->acceleration.x = 0;
    d->acceleration.y = 0;
    d->acceleration.z = 0;
}

void update_drone(Drone *d, double dt) {
    double ax, ay, az;
    ax = 0;
    ay = 0;
    az = -9.8; // Gravity
    d->acceleration.x = ax;
    d->acceleration.y = ay;
    d->acceleration.z = az;

    d->velocity.x += d->acceleration.x * dt;
    d->velocity.y += d->acceleration.y * dt;
    d->velocity.z += d->acceleration.z * dt;

    d->position.x += d->velocity.x * dt;
    d->position.y += d->velocity.y * dt;
    d->position.z += d->velocity.z * dt;
}

void print_drone(Drone *d) {
    printf("Position: (%f, %f, %f)\n", d->position.x, d->position.y, d->position.z);
    printf("Velocity: (%f, %f, %f)\n", d->velocity.x, d->velocity.y, d->velocity.z);
    printf("Acceleration: (%f, %f, %f)\n", d->acceleration.x, d->acceleration.y, d->acceleration.z);
}

int main() {
    Drone drone;
    init_drone(&drone, 0, 0, 0, 0, 0, 0);

    double dt = 0.01;
    int n = 100;

    for (int i = 0; i < n; i++) {
        update_drone(&drone, dt);
        print_drone(&drone);
    }

    return 0;
}