//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <sys/time.h>

#define NUM_PARTICLES 1000

struct particle {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
};

struct planet {
    double mass;
    double x, y, z;
};

struct simulation {
    double dt;
    struct particle particles[NUM_PARTICLES];
    struct planet planet;
};

void init_particle(struct particle *p, double x, double y, double z, double vx, double vy, double vz, double ax, double ay, double az) {
    p->x = x;
    p->y = y;
    p->z = z;
    p->vx = vx;
    p->vy = vy;
    p->vz = vz;
    p->ax = ax;
    p->ay = ay;
    p->az = az;
}

void init_planet(struct planet *p, double mass, double x, double y, double z) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->z = z;
}

double distance(double x1, double y1, double z1, double x2, double y2, double z2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1) + (z2 - z1) * (z2 - z1));
}

double force(struct planet *p, struct particle *q, double x1, double y1, double z1, double x2, double y2, double z2) {
    return -p->mass / distance(x1, y1, z1, x2, y2, z2) * (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1) + (z2 - z1) * (z2 - z1);
}

void update_particle(struct particle *p, struct planet *p_planet, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;
}

void update_planet(struct planet *p, struct particle *p_particles, double dt) {
    double total_force = 0.0;
    for (int i = 0; i < NUM_PARTICLES; i++) {
        total_force += force(p, &p_particles[i], p->x, p->y, p->z, p_particles[i].x, p_particles[i].y, p_particles[i].z);
    }
    p->x += total_force * dt / p->mass;
}

void update_simulation(struct simulation *s, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        update_particle(&s->particles[i], &s->planet, dt);
    }
    update_planet(&s->planet, &s->particles, dt);
}

void simulate(struct simulation *s) {
    int num_steps = 10000;
    double time_step = 0.01;
    for (int i = 0; i < num_steps; i++) {
        update_simulation(s, time_step);
        printf("%lf, %lf, %lf\n", s->planet.x, s->planet.y, s->planet.z);
    }
}

int main() {
    struct simulation s;
    init_planet(&s.planet, 1.0, 0.0, 0.0, 0.0);
    init_particle(&s.particles[0], 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    init_particle(&s.particles[1], 1.0, 1.0, 1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0);
    for (int i = 2; i < NUM_PARTICLES; i++) {
        s.particles[i].x = rand() / (double)RAND_MAX - 0.5;
        s.particles[i].y = rand() / (double)RAND_MAX - 0.5;
        s.particles[i].z = rand() / (double)RAND_MAX - 0.5;
    }
    s.dt = 0.01;
    simulate(&s);
    return 0;
}