//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: retro
// Planet Gravity Simulation

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structures
struct planet {
    double mass;
    double radius;
    double x;
    double y;
    double vx;
    double vy;
};

// Functions
void init_planet(struct planet *p) {
    p->mass = rand() % 1000 + 1;
    p->radius = pow(p->mass, 1.0 / 3.0);
    p->x = rand() % 1000;
    p->y = rand() % 1000;
    p->vx = rand() % 100;
    p->vy = rand() % 100;
}

void simulate_gravity(struct planet *p1, struct planet *p2) {
    double distance = sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
    double force = (p1->mass * p2->mass) / pow(distance, 2);
    double ax = force * (p2->x - p1->x) / distance;
    double ay = force * (p2->y - p1->y) / distance;
    p1->vx += ax;
    p1->vy += ay;
    p2->vx -= ax;
    p2->vy -= ay;
}

void simulate_motion(struct planet *p) {
    p->x += p->vx;
    p->y += p->vy;
}

// Main function
int main() {
    srand(time(NULL));

    struct planet planets[10];
    for (int i = 0; i < 10; i++) {
        init_planet(&planets[i]);
    }

    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 10; j++) {
            simulate_gravity(&planets[j], &planets[(j + 1) % 10]);
        }
        for (int j = 0; j < 10; j++) {
            simulate_motion(&planets[j]);
        }
    }

    for (int i = 0; i < 10; i++) {
        printf("Planet %d: mass = %.2f, radius = %.2f, x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n",
            i + 1, planets[i].mass, planets[i].radius, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }

    return 0;
}