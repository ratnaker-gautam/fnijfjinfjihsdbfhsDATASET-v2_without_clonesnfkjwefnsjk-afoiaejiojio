//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_BODIES 100 // Maximum number of bodies in simulation
#define TIME_STEP 0.01 // Time step for the simulation (in seconds)

typedef struct {
    char name[20]; // Name of the celestial body
    double mass; // Mass of the celestial body (in kg)
    double x, y; // Position of the body (in meters)
    double vx, vy; // Velocity of the body (in meters/second)
} Body;

// Function to initialize a body
void initBody(Body *body, const char *name, double mass, double x, double y, double vx, double vy) {
    strncpy(body->name, name, sizeof(body->name));
    body->mass = mass;
    body->x = x;
    body->y = y;
    body->vx = vx;
    body->vy = vy;
}

// Function to compute the gravitational force between two bodies
void computeForce(Body *a, Body *b, double *fx, double *fy) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx*dx + dy*dy);
    
    if (distance == 0) {
        *fx = 0;
        *fy = 0;
        return; // Avoid division by zero
    }
    
    double force = (G * a->mass * b->mass) / (distance * distance);
    *fx = force * (dx / distance);
    *fy = force * (dy / distance);
}

// Function to update the position and velocity of a body
void updateBody(Body *body, double ax, double ay) {
    body->vx += ax * TIME_STEP;
    body->vy += ay * TIME_STEP;
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

// Function to print the state of the bodies
void printState(Body bodies[], int count) {
    printf("Current state of the system:\n");
    for (int i = 0; i < count; i++) {
        printf("Body: %s | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
               bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

// Main function of the gravity simulation
int main() {
    Body bodies[MAX_BODIES];
    int bodyCount = 0;

    // Initialize celestial bodies (examples)
    initBody(&bodies[bodyCount++], "Sun", 1.989e30, 0, 0, 0, 0);
    initBody(&bodies[bodyCount++], "Earth", 5.972e24, 1.496e11, 0, 0, 29780);
    initBody(&bodies[bodyCount++], "Mars", 6.4171e23, 2.279e11, 0, 0, 24077);

    double fx[MAX_BODIES] = {0}, fy[MAX_BODIES] = {0};

    // Number of simulation steps
    int steps = 10000;

    for (int step = 0; step < steps; step++) {
        // Resetting forces
        memset(fx, 0, sizeof(fx));
        memset(fy, 0, sizeof(fy));

        // Calculate forces between each pair of bodies
        for (int i = 0; i < bodyCount; i++) {
            for (int j = i + 1; j < bodyCount; j++) {
                double forceX, forceY;
                computeForce(&bodies[i], &bodies[j], &forceX, &forceY);
                fx[i] += forceX;
                fy[i] += forceY;
                fx[j] -= forceX; // Equal and opposite force
                fy[j] -= forceY; // Equal and opposite force
            }
        }

        // Update position and velocity of each body based on net forces
        for (int i = 0; i < bodyCount; i++) {
            updateBody(&bodies[i], fx[i] / bodies[i].mass, fy[i] / bodies[i].mass);
        }

        // Print the current state every 100 steps
        if (step % 100 == 0) {
            printState(bodies, bodyCount);
        }
    }

    return 0;
}