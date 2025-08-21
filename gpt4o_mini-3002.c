//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11   // Gravitational constant
#define TIME_STEP 0.1   // Time step for simulation
#define NUM_STEPS 200   // Number of steps to simulate

typedef struct {
    double x, y;       // Position of the planet
    double vx, vy;     // Velocity of the planet
    double mass;       // Mass of the planet
} Planet;

void update_position(Planet *p) {
    // Update position based on current velocity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void update_velocity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    // Avoid division by zero
    if (distance == 0) return;

    double force = G * p1->mass * p2->mass / (distance * distance);
    double ax = force * dx / (distance * p1->mass); // acceleration of p1
    double ay = force * dy / (distance * p1->mass); // acceleration of p1
    
    // Update velocity based on acceleration
    p1->vx += ax * TIME_STEP;
    p1->vy += ay * TIME_STEP;
}

void print_position(Planet p1, Planet p2) {
    // Clear the screen
    printf("\033[H\033[J");
    int grid_size = 20;
    
    for (int y = grid_size; y >= -grid_size; y--) {
        for (int x = -grid_size; x <= grid_size; x++) {
            if ((int)p1.x == x && (int)p1.y == y) {
                printf("1"); // Planet 1
            } else if ((int)p2.x == x && (int)p2.y == y) {
                printf("2"); // Planet 2
            } else if (x == 0 && y == 0) {
                printf("o"); // Origin
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    // Sleep for a while
    usleep(100000); // sleep for 0.1 second
}

int main() {
    // Create two planets
    Planet earth = {0, 0, 0, 0, 5.972e24};  // Earth-like planet
    Planet moon = {10, 0, 0, 1, 7.348e22};  // Moon-like planet

    // Run the simulation
    for (int step = 0; step < NUM_STEPS; step++) {
        // Print the current position of planets
        print_position(earth, moon);
        
        // Update their velocities based on gravitational interaction
        update_velocity(&earth, &moon);
        update_velocity(&moon, &earth);
        
        // Update their positions
        update_position(&earth);
        update_position(&moon);
    }

    return 0;
}