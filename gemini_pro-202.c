//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define NUM_PLANETS 3
#define MASS 1e20 // earth mass
#define G 6.674e-11

struct point {
    double x;
    double y;
    double z;
};

struct planet {
    double mass;
    struct point pos;
    struct point vel;
    struct point acc;
};

void calculate_acceleration(struct planet *p, struct planet *q) {
    double dx = q->pos.x - p->pos.x;
    double dy = q->pos.y - p->pos.y;
    double dz = q->pos.z - p->pos.z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double a = G * q->mass / (r*r);
    p->acc.x += a * dx / r;
    p->acc.y += a * dy / r;
    p->acc.z += a * dz / r;
}

void update_velocity(struct planet *p, double dt) {
    p->vel.x += p->acc.x * dt;
    p->vel.y += p->acc.y * dt;
    p->vel.z += p->acc.z * dt;
}

void update_position(struct planet *p, double dt) {
    p->pos.x += p->vel.x * dt;
    p->pos.y += p->vel.y * dt;
    p->pos.z += p->vel.z * dt;
}

int main() {
    // initialize planets
    struct planet planets[NUM_PLANETS];
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = MASS;
        planets[i].pos.x = (i - 1) * 1e12;
        planets[i].pos.y = 0;
        planets[i].pos.z = 0;
        planets[i].vel.x = 0;
        planets[i].vel.y = 1e3;
        planets[i].vel.z = 0;
        planets[i].acc.x = 0;
        planets[i].acc.y = 0;
        planets[i].acc.z = 0;
    }

    // simulate
    double dt = 1e3;
    for (int t = 0; t < 1000; t++) {
        // calculate acceleration
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    calculate_acceleration(&planets[i], &planets[j]);
                }
            }
        }

        // update velocity
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_velocity(&planets[i], dt);
        }

        // update position
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i], dt);
        }
    }

    // print results
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f, %.2f)\n", i, planets[i].pos.x, planets[i].pos.y, planets[i].pos.z);
    }

    return 0;
}