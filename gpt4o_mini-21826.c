//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for the simulation
#define NUM_STEPS 1000 // Total simulation steps
#define SCALE 1e10 // Scale factor for visualization

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
} Body;

void initializeBodies(Body* star, Body* planet) {
    // Initialize star at the origin with a large mass
    star->x = 0.0;
    star->y = 0.0;
    star->vx = 0.0;
    star->vy = 0.0;
    star->mass = 1.989e30; // Mass of the sun in kg
    
    // Initialize planet in a circular orbit
    planet->x = 1.496e11; // 1 AU from the star
    planet->y = 0.0;
    planet->vx = 0.0;
    planet->vy = 29780; // Orbital speed of Earth in m/s
    planet->mass = 5.972e24; // Mass of Earth in kg
}

void updatePosition(Body* body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

void updateVelocity(Body* body1, Body* body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero

    double force = G * body1->mass * body2->mass / (distance * distance);
    double ax = force / body1->mass * (dx / distance);
    double ay = force / body1->mass * (dy / distance);

    body1->vx += ax * TIME_STEP;
    body1->vy += ay * TIME_STEP;
}

void printPositions(Body* star, Body* planet, int step) {
    printf("Step %d: Star at (%.2e, %.2e), Planet at (%.2e, %.2e)\n", step, 
        star->x / SCALE, star->y / SCALE, planet->x / SCALE, planet->y / SCALE);
}

int main() {
    Body star, planet;
    initializeBodies(&star, &planet);

    printf("Starting simulation of planetary motion...\n");
    for (int step = 0; step < NUM_STEPS; step++) {
        updatePosition(&planet);
        updateVelocity(&planet, &star);
        printPositions(&star, &planet, step);
        
        usleep(100000); // Sleep for 0.1 seconds (100 milliseconds) for visualization
    }

    printf("Simulation complete.\n");
    return 0;
}