//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.1  // Time increment for simulation

// Structure to represent a celestial body
typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // current position (x)
    double y;    // current position (y)
    double vx;   // current velocity (vx)
    double vy;   // current velocity (vy)
} Body;

// Function to calculate gravitational force between two bodies
void gravitational_force(Body *a, Body *b, double *fx, double *fy) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx*dx + dy*dy);
    double force = (G * a->mass * b->mass) / (distance * distance);
    
    *fx = force * (dx / distance); // Force in x direction
    *fy = force * (dy / distance); // Force in y direction
}

// Function to update the position and velocity of a body
void update_body(Body *body, double fx, double fy) {
    // Calculate acceleration
    double ax = fx / body->mass;
    double ay = fy / body->mass;

    // Update velocities
    body->vx += ax * TIME_STEP;
    body->vy += ay * TIME_STEP;

    // Update positions
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

// Function to create a new celestial body
Body create_body(const char *name, double mass, double x, double y, double vx, double vy) {
    Body body;
    snprintf(body.name, sizeof(body.name), "%s", name);
    body.mass = mass;
    body.x = x;
    body.y = y;
    body.vx = vx;
    body.vy = vy;
    return body;
}

// Function to print the state of the bodies
void print_bodies(Body bodies[], int count) {
    for(int i = 0; i < count; i++) {
        printf("%s: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", 
            bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

// Main simulation function
int main() {
    // Create celestial bodies representing two lovers: Star and Planet
    Body star = create_body("Star", 1.989e30, 0.0, 0.0, 0.0, 0.0); // Sun-like star
    Body planet = create_body("Planet", 5.972e24, 1.496e11, 0.0, 0.0, 29780.0); // Earth-like planet

    // Array to hold the bodies
    Body bodies[2] = {star, planet};

    printf("In the cosmic waltz of love...\n");
    
    // Simulate the dance of orbiting bodies
    double fx, fy;

    for (int time = 0; time < 1000; time++) { // Simulate for a while
        // Calculate gravitational forces
        gravitational_force(&bodies[0], &bodies[1], &fx, &fy);
        update_body(&bodies[1], fx, fy); // Update planet's state

        // Print the current state of bodies
        print_bodies(bodies, 2);
        printf("\nThe universe watches over them...\n");

        // Add a romantic pause
        for (volatile long i = 0; i < 1e7; i++); // A small delay
    }

    printf("As time drifts on, their love becomes eternal.\n");
    return 0;
}