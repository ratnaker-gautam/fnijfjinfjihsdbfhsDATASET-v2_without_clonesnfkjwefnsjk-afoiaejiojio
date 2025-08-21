//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11  // Gravitational constant
#define DT 0.01      // Time step

// Define the structure of a body
typedef struct {
    double m;      // Mass
    double x;      // x-coordinate
    double y;      // y-coordinate
    double vx;     // x-velocity
    double vy;     // y-velocity
} Body;

// Initialize the bodies
Body bodies[10];
int nbodies = 10;
double t = 0.0;

// Calculate the gravitational force between two bodies
void calculate_force(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * body1->m * body2->m / (r * r);
    body1->vx += f * dx / r / body1->m * DT;
    body1->vy += f * dy / r / body1->m * DT;
    body2->vx -= f * dx / r / body2->m * DT;
    body2->vy -= f * dy / r / body2->m * DT;
}

// Update the positions and velocities of the bodies
void update_bodies() {
    for (int i = 0; i < nbodies; i++) {
        for (int j = i + 1; j < nbodies; j++) {
            calculate_force(&bodies[i], &bodies[j]);
        }
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }
}

// Print the positions and velocities of the bodies
void print_bodies() {
    for (int i = 0; i < nbodies; i++) {
        printf("Body %d: (%.2f, %.2f), (%.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bodies
    for (int i = 0; i < nbodies; i++) {
        bodies[i].m = rand() % 100 + 1;
        bodies[i].x = rand() % 1000;
        bodies[i].y = rand() % 1000;
        bodies[i].vx = 0;
        bodies[i].vy = 0;
    }

    // Update the bodies
    while (t < 1000.0) {
        update_bodies();
        t += DT;
    }

    // Print the bodies
    print_bodies();

    return 0;
}