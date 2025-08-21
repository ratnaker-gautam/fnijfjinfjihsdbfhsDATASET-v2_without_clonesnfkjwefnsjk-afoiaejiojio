//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1000 // Time step in milliseconds
#define NUM_STEPS 10000 // Number of simulation steps

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Body;

void update_body(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // prevent division by zero

    double force = G * (body1->mass * body2->mass) / (distance * distance);
    double fx = (force * dx) / distance;
    double fy = (force * dy) / distance;

    body1->vx += fx / body1->mass * (TIME_STEP / 1000.0);
    body1->vy += fy / body1->mass * (TIME_STEP / 1000.0);
    body2->vx -= fx / body2->mass * (TIME_STEP / 1000.0);
    body2->vy -= fy / body2->mass * (TIME_STEP / 1000.0);
}

void move_body(Body *body) {
    body->x += body->vx * (TIME_STEP / 1000.0);
    body->y += body->vy * (TIME_STEP / 1000.0);
}

void print_position(Body *body1, Body *body2, int step) {
    printf("Step %d: Body1: (%.2f, %.2f) | Body2: (%.2f, %.2f)\n", 
           step, body1->x, body1->y, body2->x, body2->y);
}

int main() {
    Body body1 = {0.0, 0.0, 0.0, 0.0, 5.972e24}; // Earth-like body
    Body body2 = {1.496e11, 0.0, 0.0, 29780.0, 7.348e22}; // Moon-like body

    printf("Starting simulation of planetary motion...\n");
    
    for (int step = 0; step < NUM_STEPS; step++) {
        update_body(&body1, &body2);
        move_body(&body1);
        move_body(&body2);
        
        print_position(&body1, &body2, step);
        
        usleep(TIME_STEP * 1000); // Sleep for TIME_STEP milliseconds
    }

    printf("Simulation complete.\n");
    return 0;
}