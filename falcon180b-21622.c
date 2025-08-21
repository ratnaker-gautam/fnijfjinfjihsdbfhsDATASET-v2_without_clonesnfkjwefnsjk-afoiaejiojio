//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 9.81

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    Vector pos, vel, acc;
    double mass;
    double radius;
} Vehicle;

Vehicle create_vehicle(double x, double y, double z, double mass, double radius) {
    Vehicle v;
    v.pos.x = x;
    v.pos.y = y;
    v.pos.z = z;
    v.vel.x = 0;
    v.vel.y = 0;
    v.vel.z = 0;
    v.acc.x = 0;
    v.acc.y = 0;
    v.acc.z = 0;
    v.mass = mass;
    v.radius = radius;
    return v;
}

void update_vehicle(Vehicle* v, double dt) {
    Vector f;
    f.x = 0;
    f.y = 0;
    f.z = -G * v->mass;
    v->acc.x = f.x;
    v->acc.y = f.y;
    v->acc.z = f.z;
    v->vel.x += v->acc.x * dt;
    v->vel.y += v->acc.y * dt;
    v->vel.z += v->acc.z * dt;
    v->pos.x += v->vel.x * dt;
    v->pos.y += v->vel.y * dt;
    v->pos.z += v->vel.z * dt;
}

void print_vehicle(Vehicle v) {
    printf("Position: (%f, %f, %f)\n", v.pos.x, v.pos.y, v.pos.z);
    printf("Velocity: (%f, %f, %f)\n", v.vel.x, v.vel.y, v.vel.z);
    printf("Acceleration: (%f, %f, %f)\n", v.acc.x, v.acc.y, v.acc.z);
    printf("Mass: %f\n", v.mass);
    printf("Radius: %f\n", v.radius);
}

int main() {
    srand(time(NULL));
    Vehicle v = create_vehicle(0, 0, 0, 1000, 1);
    double dt = 0.01;
    int i;
    for (i = 0; i < 100; i++) {
        update_vehicle(&v, dt);
        print_vehicle(v);
    }
    return 0;
}