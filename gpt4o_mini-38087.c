//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Time step in seconds
#define NUM_STEPS 100 // Number of steps to simulate

typedef struct {
    double x;         // X position
    double y;         // Y position
    double mass;      // Mass of the planet
    double vx;        // Velocity in X direction
    double vy;        // Velocity in Y direction
} Planet;

void print_position(Planet *p) {
    printf("Planet Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
           p->x, p->y, p->vx, p->vy);
}

void update_position(Planet *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void apply_gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero

    // Calculate gravitational force
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    
    // Calculate acceleration
    double ax1 = force * dx / (p1->mass * distance);
    double ay1 = force * dy / (p1->mass * distance);
    double ax2 = -force * dx / (p2->mass * distance);
    double ay2 = -force * dy / (p2->mass * distance);

    // Update velocities
    p1->vx += ax1 * TIME_STEP;
    p1->vy += ay1 * TIME_STEP;
    p2->vx += ax2 * TIME_STEP;
    p2->vy += ay2 * TIME_STEP;
}

int main() {
    // Initializing planets
    Planet planet1 = {0.0, 0.0, 5.972e24, 0.0, 0.0}; // Earth-like planet
    Planet planet2 = {1.0e7, 0.0, 7.348e22, 0.0, 1022.0}; // Moon-like planet; velocity set to create orbit

    printf("Simulating gravitational interaction between two planets:\n");

    for (int step = 0; step < NUM_STEPS; step++) {
        printf("\nTime: %d seconds\n", step * TIME_STEP);
        print_position(&planet1);
        print_position(&planet2);

        // Apply gravity
        apply_gravity(&planet1, &planet2);

        // Update positions
        update_position(&planet1);
        update_position(&planet2);

        // Delay for a smoother output
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}