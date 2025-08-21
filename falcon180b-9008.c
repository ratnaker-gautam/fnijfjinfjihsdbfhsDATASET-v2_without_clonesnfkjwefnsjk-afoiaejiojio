//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.674e-11
#define STEP 0.01
#define MAX_BODIES 10000
#define MAX_STEPS 1000000

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
} Body;

Body bodies[MAX_BODIES];
int nbodies = 0;

void add_body(double x, double y, double z, double vx, double vy, double vz, double mass) {
    if (nbodies >= MAX_BODIES) {
        printf("Maximum number of bodies reached.\n");
        exit(1);
    }
    bodies[nbodies] = (Body) {
       .x = x,
       .y = y,
       .z = z,
       .vx = vx,
       .vy = vy,
       .vz = vz,
       .ax = 0,
       .ay = 0,
       .az = 0,
       .mass = mass
    };
    nbodies++;
}

void force(Body a, Body b, double dx, double dy, double dz, double r) {
    double fx = (b.mass * G) / (r * r * r) * dx;
    double fy = (b.mass * G) / (r * r * r) * dy;
    double fz = (b.mass * G) / (r * r * r) * dz;
    a.ax -= fx;
    a.ay -= fy;
    a.az -= fz;
    b.ax += fx;
    b.ay += fy;
    b.az += fz;
}

void update_velocity(Body b, double dt) {
    b.vx += b.ax * dt;
    b.vy += b.ay * dt;
    b.vz += b.az * dt;
}

void update_position(Body b, double dt) {
    b.x += b.vx * dt;
    b.y += b.vy * dt;
    b.z += b.vz * dt;
}

void simulation(double dt) {
    for (int i = 0; i < nbodies; i++) {
        Body a = bodies[i];
        for (int j = i + 1; j < nbodies; j++) {
            Body b = bodies[j];
            double dx = b.x - a.x;
            double dy = b.y - a.y;
            double dz = b.z - a.z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            if (r > 0) {
                force(a, b, dx, dy, dz, r);
            }
        }
        update_velocity(a, dt);
        update_position(a, dt);
    }
}

int main() {
    srand(time(NULL));
    add_body(0, 0, 0, 0, 0, 0, 1000);
    add_body(10, 0, 0, -10, 0, 0, 100);
    add_body(0, 10, 0, 0, -10, 0, 100);
    add_body(10, 10, 0, 10, 10, 0, 100);
    simulation(STEP);
    return 0;
}