//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step for simulation in seconds
#define PI 3.14159265358979323846

// Structure to represent a celestial body
typedef struct {
    char name[30];
    double mass; // Mass in kg
    double radius; // Radius in meters
    double posX; // Position in X
    double posY; // Position in Y
    double velX; // Velocity in X
    double velY; // Velocity in Y
} Body;

// Function to calculate the gravitational force between two bodies
void calculate_gravitational_force(Body *a, Body *b, double *forceX, double *forceY) {
    double distX = b->posX - a->posX;
    double distY = b->posY - a->posY;
    double distance = sqrt(distX * distX + distY * distY);
    
    // Avoid division by zero
    if (distance == 0) {
        *forceX = 0;
        *forceY = 0;
        return;
    }
    
    double force = G * (a->mass * b->mass) / (distance * distance);
    
    *forceX = force * (distX / distance);
    *forceY = force * (distY / distance);
}

// Function to update the position and velocity of a celestial body
void update_body(Body *body, double totalForceX, double totalForceY) {
    // Update velocities
    double accelX = totalForceX / body->mass;
    double accelY = totalForceY / body->mass;
    body->velX += accelX * TIME_STEP;
    body->velY += accelY * TIME_STEP;

    // Update positions
    body->posX += body->velX * TIME_STEP;
    body->posY += body->velY * TIME_STEP;
}

// Function to print the state of the celestial body
void print_body_state(Body *body) {
    printf("Body: %s\n", body->name);
    printf("Position: (%.2f, %.2f)\n", body->posX, body->posY);
    printf("Velocity: (%.2f, %.2f)\n", body->velX, body->velY);
    printf("Mass: %.2e kg\n", body->mass);
    printf("Radius: %.2f m\n\n", body->radius);
}

// Main function to run the simulation
int main() {
    // Create celestial bodies
    Body earth = {"Earth", 5.972e24, 6371000, 0, 0, 0, 0};
    Body moon = {"Moon", 7.348e22, 1737000, 384400000, 0, 0, 1022}; // Initial velocity of Moon

    int steps = 1000; // Number of simulation steps
    printf("Starting Gravity Simulation...\n\n");

    for (int step = 0; step < steps; step++) {
        double forceX1 = 0, forceY1 = 0;
        double forceX2 = 0, forceY2 = 0;
        
        // Calculate gravitational forces
        calculate_gravitational_force(&earth, &moon, &forceX1, &forceY1);
        forceX2 = -forceX1; // Equal and opposite force
        forceY2 = -forceY1;

        // Update bodies
        update_body(&earth, forceX1, forceY1);
        update_body(&moon, forceX2, forceY2);

        // Print state
        printf("Step %d:\n", step + 1);
        print_body_state(&earth);
        print_body_state(&moon);
    }

    printf("Gravity Simulation Finished!\n");
    return 0;
}