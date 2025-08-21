//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

struct Particle {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
};

struct Planet {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
};

void update_acceleration(struct Particle *p, struct Planet *planet) {
    double dx = p->x - planet->x;
    double dy = p->y - planet->y;
    double dz = p->z - planet->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * planet->mass / (r * r);
    p->ax = f * dx / r;
    p->ay = f * dy / r;
    p->az = f * dz / r;
}

void update_velocity(struct Particle *p) {
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

void update_position(struct Particle *p) {
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
}

void simulate(int num_particles, int num_planets, struct Particle particles[], struct Planet planets[]) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = 0; j < num_planets; j++) {
            update_acceleration(&particles[i], &planets[j]);
        }
        update_velocity(&particles[i]);
        update_position(&particles[i]);
    }
}

int main() {
    int num_particles = 1000;
    int num_planets = 10;

    struct Particle particles[num_particles];
    struct Planet planets[num_planets];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000 - 500;
        particles[i].y = rand() % 1000 - 500;
        particles[i].z = rand() % 1000 - 500;
        particles[i].vx = (rand() % 20 - 10) / 10.0;
        particles[i].vy = (rand() % 20 - 10) / 10.0;
        particles[i].vz = (rand() % 20 - 10) / 10.0;
        particles[i].mass = 1.0;
    }

    for (int i = 0; i < num_planets; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = (rand() % 20 - 10) / 10.0;
        planets[i].vy = (rand() % 20 - 10) / 10.0;
        planets[i].vz = (rand() % 20 - 10) / 10.0;
        planets[i].mass = 1000.0;
    }

    simulate(num_particles, num_planets, particles, planets);

    return 0;
}