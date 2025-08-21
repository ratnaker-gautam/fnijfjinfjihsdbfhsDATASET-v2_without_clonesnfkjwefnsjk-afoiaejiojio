//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Define constants
#define G 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01 // Time step for simulation (seconds)
#define NUM_BODIES 5 // Number of bodies in the simulation

// Structure to represent a body in the simulation
typedef struct {
    double mass; // Mass of the body (kg)
    double x;    // X position (m)
    double y;    // Y position (m)
    double vx;   // X velocity (m/s)
    double vy;   // Y velocity (m/s)
} Body;

// Function to initialize bodies
void init_bodies(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = (rand() % 100 + 1) / 10.0; // Mass between 0.1 and 10 kg
        bodies[i].x = rand() % 100; // Random initial position in x (0 to 99 m)
        bodies[i].y = rand() % 100; // Random initial position in y (0 to 99 m)
        bodies[i].vx = ((rand() % 200) - 100) / 10.0; // Random initial velocity (m/s)
        bodies[i].vy = ((rand() % 200) - 100) / 10.0; // Random initial velocity (m/s)
    }
}

// Function to update the position of a body
void update_body(Body *body) {
    body->vy -= G * TIME_STEP; // Apply gravity
    body->x += body->vx * TIME_STEP; // Update position
    body->y += body->vy * TIME_STEP;
}

// Function to print the status of all bodies
void print_bodies(Body bodies[]) {
    printf("----------------------------\n");
    printf("Mass (kg) | X (m) | Y (m) | Vx (m/s) | Vy (m/s)\n");
    printf("----------------------------\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%10.2f | %5.2f | %5.2f | %7.2f | %7.2f\n",
               bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("----------------------------\n");
}

// Function to check for collision with the ground
void check_ground_collision(Body *body) {
    if (body->y < 0) {
        body->y = 0; // Reset y position to 0
        body->vy = -body->vy * 0.75; // Reverse and reduce velocity (simulate bounce)
    }
}

// Main function
int main() {
    Body bodies[NUM_BODIES];
    srand(time(NULL)); // Seed the random number generator
    init_bodies(bodies); // Initialize bodies

    // Simulation loop
    while (1) {
        print_bodies(bodies); // Print status of bodies
        for (int i = 0; i < NUM_BODIES; i++) {
            update_body(&bodies[i]); // Update each body
            check_ground_collision(&bodies[i]); // Check for ground collision
        }
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0; // Program will never reach here
}