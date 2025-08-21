//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double ax;
    double ay;
    double az;
    double mass;
} Particle;

void init_particle(Particle *p, double x, double y, double z, double vx, double vy, double vz, double mass) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->mass = mass;
}

void print_particle(Particle p) {
    printf("(%f, %f, %f), v=(%f, %f, %f), a=(%f, %f, %f)\n", p.x, p.y, p.z, p.vx, p.vy, p.vz, p.ax, p.ay, p.az);
}

void update_acceleration(Particle *p, double dt) {
    double r2 = p->x * p->x + p->y * p->y + p->z * p->z;
    double r = sqrt(r2);
    double F = G * p->mass;
    p->ax = F * p->x / r2;
    p->ay = F * p->y / r2;
    p->az = F * p->z / r2;
}

void update_velocity(Particle *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
}

void update_position(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

int main() {
    Particle earth, moon;
    init_particle(&earth, 0, 0, 0, 0, 0, 0, 5.972e24);
    init_particle(&moon, 384400, 0, 0, 0, 0, 0, 7.3477e22);

    double dt = 60; // Time step in seconds

    for (int i = 0; i < 1000; i++) {
        update_acceleration(&earth, dt);
        update_acceleration(&moon, dt);
        update_velocity(&earth, dt);
        update_velocity(&moon, dt);
        update_position(&earth, dt);
        update_position(&moon, dt);
        print_particle(earth);
        print_particle(moon);
    }

    return 0;
}