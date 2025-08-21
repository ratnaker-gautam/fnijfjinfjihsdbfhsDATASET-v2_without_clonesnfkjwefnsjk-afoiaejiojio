//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time step (seconds)
#define PI 3.14159265358979323846
#define MAX_BODIES 100

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Body;

void initialize_body(Body *body, double x, double y, double vx, double vy, double mass) {
    body->x = x;
    body->y = y;
    body->vx = vx;
    body->vy = vy;
    body->mass = mass;
}

void update_position(Body *body) {
    body->x += body->vx * DT;
    body->y += body->vy * DT;
}

void apply_gravity(Body *b1, Body *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance < 1e-5) return; // Prevent singularity

    double force = (G * b1->mass * b2->mass) / (distance * distance);
    double fx = (force * dx) / distance; // Force component in x direction
    double fy = (force * dy) / distance; // Force component in y direction

    b1->vx += fx / b1->mass * DT;
    b1->vy += fy / b1->mass * DT;
    b2->vx -= fx / b2->mass * DT;
    b2->vy -= fy / b2->mass * DT;
}

void print_bodies(Body *bodies, int count) {
    for (int i = 0; i < count; i++) {
        printf("Body %d: Position (%.2f, %.2f) Velocity (%.2f, %.2f) Mass %.2f\n", 
               i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy, bodies[i].mass);
    }
}

int main() {
    Body bodies[MAX_BODIES];
    int body_count = 0;

    // Initialize some celestial bodies
    initialize_body(&bodies[body_count++], 0.0, 0.0, 0.0, 0.0, 10.0); // Central body
    initialize_body(&bodies[body_count++], 1.0, 0.0, 0.0, 1.0, 1.0);  // Orbiting body 

    // Simulation loop
    for (int step = 0; step < 1000; step++) {
        for (int i = 0; i < body_count; i++) {
            update_position(&bodies[i]);
        }

        // Apply gravity
        for (int i = 0; i < body_count; i++) {
            for (int j = i + 1; j < body_count; j++) {
                apply_gravity(&bodies[i], &bodies[j]);
            }
        }

        // Clear the screen
        printf("\033[H\033[J"); // ANSI escape codes to clear the screen
        printf("Time: %.2fs\n", step * DT);
        print_bodies(bodies, body_count);
        usleep(100000); // Sleep for 0.1 second
    }

    return 0;
}