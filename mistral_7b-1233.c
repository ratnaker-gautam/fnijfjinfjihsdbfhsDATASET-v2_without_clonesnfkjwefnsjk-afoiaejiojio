//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define N 10
#define G 9.81

typedef struct {
    double mass;
    double pos;
    double vel;
    double force;
} particle_t;

typedef struct {
    double k;
    double rest_len;
    double len;
} spring_t;

void simulate(particle_t* p1, particle_t* p2, spring_t* s, double dt) {
    double k_force, delta_len, dist;

    dist = p2->pos - p1->pos;
    delta_len = dist - s->rest_len;

    k_force = s->k * delta_len;

    p1->force += k_force;
    p2->force -= k_force;
}

void update(particle_t* p, double dt) {
    double a, v_new;

    a = p->force / p->mass;
    v_new = p->vel + a * dt;
    p->vel = v_new;
    p->pos += v_new * dt;
    p->force = 0;
}

int main() {
    particle_t p1, p2;
    spring_t s;
    double dt, k, rest_len, mass1, mass2;
    int i;

    mass1 = 1.0;
    mass2 = 2.0;
    k = 1.0;
    rest_len = 1.0;
    s.k = k;
    s.rest_len = rest_len;

    p1.mass = mass1;
    p1.pos = 0.0;
    p1.vel = 0.0;

    p2.mass = mass2;
    p2.pos = rest_len;
    p2.vel = 0.0;

    dt = 0.01;

    for (i = 0; i < N; i++) {
        simulate(&p1, &p2, &s, dt);
        update(&p1, dt);
        update(&p2, dt);
        printf("p1: %f, %f, %f\n", p1.pos, p1.vel, p1.force);
        printf("p2: %f, %f, %f\n", p2.pos, p2.vel, p2.force);
    }

    return 0;
}