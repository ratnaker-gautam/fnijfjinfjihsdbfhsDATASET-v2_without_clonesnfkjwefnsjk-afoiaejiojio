//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
/* C Planet Gravity Simulation */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PLANET_NUM 10
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.01
#define MAX_DISTANCE 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double mass;
} Planet;

void init_planet(Planet *p, int id) {
    p->x = rand() % 2000 - 1000;
    p->y = rand() % 2000 - 1000;
    p->z = rand() % 2000 - 1000;
    p->vx = (rand() % 100 - 50) / 50.0;
    p->vy = (rand() % 100 - 50) / 50.0;
    p->vz = (rand() % 100 - 50) / 50.0;
    p->mass = rand() % 100 + 1;
}

void move_planet(Planet *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
    p->z += p->vz * TIME_STEP;
}

void gravity_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    if (distance > 0 && distance < MAX_DISTANCE) {
        double force = GRAVITY_CONSTANT * p1->mass * p2->mass / (distance * distance);
        p1->vx -= force * dx / distance;
        p1->vy -= force * dy / distance;
        p1->vz -= force * dz / distance;
        p2->vx += force * dx / distance;
        p2->vy += force * dy / distance;
        p2->vz += force * dz / distance;
    }
}

void simulation(Planet *planets, int num_planets) {
    srand(time(NULL));
    for (int i = 0; i < num_planets; i++) {
        init_planet(&planets[i], i);
    }

    while (1) {
        for (int i = 0; i < num_planets; i++) {
            move_planet(&planets[i]);
        }
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                gravity_force(&planets[i], &planets[j]);
            }
        }
    }
}

int main() {
    Planet planets[PLANET_NUM];
    simulation(planets, PLANET_NUM);
    return 0;
}