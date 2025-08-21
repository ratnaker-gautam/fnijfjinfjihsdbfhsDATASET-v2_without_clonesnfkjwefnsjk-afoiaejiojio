//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.01 // time step for simulation
#define NUM_BODIES 5 // number of celestial bodies
#define WIDTH 800 // width of simulation space
#define HEIGHT 600 // height of simulation space

typedef struct {
    double mass; // in kg
    double x, y; // position in 2D space
    double vx, vy; // velocity in 2D space
} Body;

void initialize_bodies(Body bodies[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = rand() % 1000 + 1; // mass between 1 and 1000 kg
        bodies[i].x = (double)(rand() % WIDTH); // random x position
        bodies[i].y = (double)(rand() % HEIGHT); // random y position
        bodies[i].vx = (rand() % 100) * 0.01; // random velocity
        bodies[i].vy = (rand() % 100) * 0.01; // random velocity
    }
}

double calculate_force(Body *a, Body *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance < 1.0) return 0; // Prevent division by zero

    return (G * a->mass * b->mass) / (distance * distance);
}

void update_velocities(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        double fx_total = 0.0, fy_total = 0.0;

        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double force = calculate_force(&bodies[i], &bodies[j]);
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);

                fx_total += (force * dx) / distance;
                fy_total += (force * dy) / distance;
            }
        }

        bodies[i].vx += fx_total / bodies[i].mass * TIME_STEP;
        bodies[i].vy += fy_total / bodies[i].mass * TIME_STEP;
    }
}

void update_positions(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;

        // Boundary conditions
        if (bodies[i].x < 0 || bodies[i].x > WIDTH) bodies[i].vx *= -1;
        if (bodies[i].y < 0 || bodies[i].y > HEIGHT) bodies[i].vy *= -1;
    }
}

void print_bodies(const Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Mass = %.2f kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    Body bodies[NUM_BODIES];
    initialize_bodies(bodies);

    for (int step = 0; step < 10000; step++) {
        printf("Step %d:\n", step);
        print_bodies(bodies);
        update_velocities(bodies);
        update_positions(bodies);
        
        // Simulate time delay for better visualization in an extended version
        // usleep(10000); // Uncomment for a real-time simulation delay
    }

    return 0;
}