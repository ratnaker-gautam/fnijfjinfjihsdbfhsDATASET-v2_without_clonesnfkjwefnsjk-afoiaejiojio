//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_BODIES 5
#define TIME_STEP 0.1
#define G 6.67430e-11

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
} Body;

void initialize_bodies(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 100 - 50; // random x position
        bodies[i].y = rand() % 100 - 50; // random y position
        bodies[i].vx = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // random velocity x
        bodies[i].vy = ((double)rand() / RAND_MAX) * 2.0 - 1.0; // random velocity y
        bodies[i].mass = (rand() % 10 + 1) * 1e24; // random mass
    }
}

void update_forces(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0;
        forces[i][1] = 0;
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
            }
        }
    }
}

void update_positions(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vx += forces[i][0] / bodies[i].mass * TIME_STEP;
        bodies[i].vy += forces[i][1] / bodies[i].mass * TIME_STEP;
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void print_bodies(const Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Pos(%.2f, %.2f) Vel(%.2f, %.2f) Mass(%.2e)\n",
               i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy, bodies[i].mass);
    }
}

int main() {
    srand(time(NULL));
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][2];

    initialize_bodies(bodies);

    for (int step = 0; step < 100; step++) {
        printf("Time Step: %d\n", step);
        update_forces(bodies, forces);
        update_positions(bodies, forces);
        print_bodies(bodies);
        printf("\n");
    }
    
    return 0;
}