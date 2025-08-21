//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.1  // Simulation time step
#define NUM_STEPS 100  // Number of steps in the simulation

// Structure to represent a celestial body
typedef struct {
    double mass;      // Mass of the body (in kg)
    double x, y;     // Position (in meters)
    double vx, vy;   // Velocity (in meters/second)
} Body;

// Function to calculate the gravitational force between two bodies
void calculate_gravity(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * body1->mass * body2->mass) / (distance * distance);

    // Normalize the direction of the force
    double fx = force * (dx / distance);
    double fy = force * (dy / distance);

    // Update velocities based on the force of gravity
    body1->vx += fx / body1->mass * TIME_STEP;
    body1->vy += fy / body1->mass * TIME_STEP;
    body2->vx -= fx / body2->mass * TIME_STEP;  // Equal and opposite force
    body2->vy -= fy / body2->mass * TIME_STEP;  // Equal and opposite force
}

// Function to update the position of a body
void update_position(Body *body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

void print_state(int step, Body *body1, Body *body2) {
    printf("Step %d:\n", step);
    printf("Body 1: Mass = %.2e kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n",
           body1->mass, body1->x, body1->y, body1->vx, body1->vy);
    printf("Body 2: Mass = %.2e kg, Position = (%.2f, %.2f), Velocity = (%.2f, %.2f)\n",
           body2->mass, body2->x, body2->y, body2->vx, body2->vy);
    printf("---\n");
    fflush(stdout); // Flush output to ensure it's printed immediately
}

int main() {
    // Initialize bodies
    Body body1 = {5.972e24, 0, 0, 0, 0}; // Earth-like body
    Body body2 = {7.348e22, 384400000, 0, 0, 1022}; // Moon-like body

    printf("Starting gravity simulation between two bodies:\n\n");
    
    // Run the simulation for a number of steps
    for (int step = 0; step < NUM_STEPS; step++) {
        calculate_gravity(&body1, &body2);
        update_position(&body1);
        update_position(&body2);
        print_state(step, &body1, &body2);
        usleep(500000); // Sleep for half a second
    }

    return 0;
}