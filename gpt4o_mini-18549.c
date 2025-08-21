//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 0.1 // Gravitational constant
#define DELTA_T 0.1 // Time step
#define NUM_STEPS 100 // Number of simulation steps

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

// Function to calculate the distance between two particles
double distance(Particle *p1, Particle *p2) {
    return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

// Function to update the velocity and position of the particles
void update_particles(Particle *p1, Particle *p2) {
    double dist = distance(p1, p2);
    if (dist == 0) return; // Prevent division by zero

    // Calculate gravitational force
    double force = G / (dist * dist);

    // Compute unit vector in the direction of p2 from p1
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double ux = dx / dist;
    double uy = dy / dist;

    // Update velocities based on gravitational attraction
    p1->vx += force * ux * DELTA_T;
    p1->vy += force * uy * DELTA_T;
    p2->vx -= force * ux * DELTA_T;
    p2->vy -= force * uy * DELTA_T;

    // Update positions
    p1->x += p1->vx * DELTA_T;
    p1->y += p1->vy * DELTA_T;
    p2->x += p2->vx * DELTA_T;
    p2->y += p2->vy * DELTA_T;
}

// Function to print the particle's position
void print_positions(Particle *p1, Particle *p2) {
    system("clear"); // Clear the terminal for the next frame
    int i;
    for (i = 0; i < 20; i++) {
        printf("\n");
    }
    for (i = 0; i < 50; i++) {
        if (i == (int)(p1->y * 2) && (int)(p1->x * 7) < 50) {
            printf("A"); // Represent particle A
        } else if (i == (int)(p2->y * 2) && (int)(p2->x * 7) < 50) {
            printf("B"); // Represent particle B
        } else {
            printf(" ");
        }
    }
    printf("\n");
    printf("Particle A Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", p1->x, p1->y, p1->vx, p1->vy);
    printf("Particle B Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", p2->x, p2->y, p2->vx, p2->vy);
}

int main() {
    Particle A = {0.5, 0.5, 0.0, 0.0}; // Initialize particle A's position and velocity
    Particle B = {0.8, 0.5, 0.0, 0.0}; // Initialize particle B's position and velocity

    printf("Two particles are dancing under the stars...\n\n");

    // Simulate the romantic dance of the particles
    for (int step = 0; step < NUM_STEPS; step++) {
        print_positions(&A, &B); // Print current positions
        update_particles(&A, &B); // Update their positions and velocities
        usleep(100000); // Sleep for a while to create a delay
    }

    printf("Their paths intertwined, a romance of physics...\n");
    printf("Forever dancing in the embrace of gravity's love.\n");
    return 0;
}