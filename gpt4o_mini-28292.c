//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265359
#define MAX_BODIES 100
#define TIME_STEP 0.1 // Time step for simulation

typedef struct {
    char name[20];
    double mass; // in kilograms
    double x;    // x position
    double y;    // y position
    double vx;   // velocity in x
    double vy;   // velocity in y
} Body;

void initialize_bodies(Body bodies[], int *count) {
    strcpy(bodies[0].name, "Earth");
    bodies[0].mass = 5.972e24; // kg
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;

    strcpy(bodies[1].name, "Moon");
    bodies[1].mass = 7.347673e22; // kg
    bodies[1].x = 384400000; // meters from Earth
    bodies[1].y = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 1022; // orbit speed

    *count = 2;
}

double distance(Body a, Body b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void update_velocities(Body bodies[], int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            if (i != j) {
                double dist = distance(bodies[i], bodies[j]);
                double force = (G * bodies[i].mass * bodies[j].mass) / (dist * dist);
                double fx = force * (bodies[j].x - bodies[i].x) / dist;
                double fy = force * (bodies[j].y - bodies[i].y) / dist;
                
                bodies[i].vx += fx / bodies[i].mass * TIME_STEP;
                bodies[i].vy += fy / bodies[i].mass * TIME_STEP;
            }
        }
    }
}

void update_positions(Body bodies[], int count) {
    for (int i = 0; i < count; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

void print_bodies(Body bodies[], int count, int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < count; i++) {
        printf(" - %s: Position (%f, %f) | Velocity (%f, %f)\n",
                bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    Body bodies[MAX_BODIES];
    int count;
    
    initialize_bodies(bodies, &count);

    for (int step = 0; step < 100; step++) { // Simulate for 100 steps
        update_velocities(bodies, count);
        update_positions(bodies, count);
        print_bodies(bodies, count, step);
        usleep(100000); // Sleep for 0.1 seconds for better visualization
    }

    return 0;
}