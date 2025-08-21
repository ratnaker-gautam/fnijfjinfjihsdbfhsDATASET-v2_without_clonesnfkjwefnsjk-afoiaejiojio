//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Constants
#define WORLD_SIZE 100
#define GRAVITY 9.81
#define DT 0.01

// Define the particle struct
typedef struct {
    double x, y;          // Position
    double vx, vy;        // Velocity
    double m;            // Mass
} particle;

// Create the world
particle world[WORLD_SIZE];

// Initialize the world
void init_world() {
    srand(time(NULL));

    // Create the particles
    for (int i = 0; i < WORLD_SIZE; i++) {
        world[i].x = rand() % 100;
        world[i].y = rand() % 100;
        world[i].vx = rand() % 10 - 5;
        world[i].vy = rand() % 10 - 5;
        world[i].m = rand() % 10 + 1;
    }
}

// Update the world
void update_world() {
    // Update the positions and velocities of the particles
    for (int i = 0; i < WORLD_SIZE; i++) {
        // Update the position
        world[i].x += world[i].vx * DT;
        world[i].y += world[i].vy * DT;

        // Update the velocity
        world[i].vx += -GRAVITY * DT;
    }
}

// Draw the world
void draw_world() {
    // Clear the screen
    system("clear");

    // Draw the particles
    for (int i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: (%f, %f)\n", i, world[i].x, world[i].y);
    }
}

// Main function
int main() {
    // Initialize the world
    init_world();

    // Update the world
    update_world();

    // Draw the world
    draw_world();

    return 0;
}