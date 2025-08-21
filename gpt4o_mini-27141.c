//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant

// Structure to represent a celestial body
typedef struct {
    char name[30];
    double mass; // in kg
    double x, y; // position in meters
    double vx, vy; // velocity in m/s
} Body;

// Function prototypes
void initializeBody(Body *body, const char *name, double mass, double x, double y, double vx, double vy);
void simulateGravity(Body *bodies, int numBodies, double dt);
void printBodies(const Body *bodies, int numBodies);

int main() {
    const int numBodies = 3;
    Body bodies[numBodies];

    // Initialize bodies
    initializeBody(&bodies[0], "Earth", 5.972e24, 0, 0, 0, 0);
    initializeBody(&bodies[1], "Moon", 7.35e22, 384400000, 0, 0, 1022); // Approx. distance from Earth and orbital speed
    initializeBody(&bodies[2], "Satellite", 500, 384400000 + 1000000, 0, 0, 1500); // A satellite close to the moon

    double dt = 60; // Simulation time step in seconds
    int steps = 10000; // Total number of simulation steps

    // Output header
    printf("Simulation of Body Positions\n");
    printf("Time (s), Earth (x,y), Moon (x,y), Satellite (x,y)\n");

    // Simulation loop
    for (int step = 0; step < steps; step++) {
        simulateGravity(bodies, numBodies, dt);
        printf("%d, (%.2f, %.2f), (%.2f, %.2f), (%.2f, %.2f)\n", 
                step * dt, 
                bodies[0].x, bodies[0].y,
                bodies[1].x, bodies[1].y,
                bodies[2].x, bodies[2].y);
    }

    return 0;
}

// Function to initialize a body
void initializeBody(Body *body, const char *name, double mass, double x, double y, double vx, double vy) {
    strncpy(body->name, name, sizeof(body->name) - 1);
    body->mass = mass;
    body->x = x;
    body->y = y;
    body->vx = vx;
    body->vy = vy;
}

// Function to simulate gravitational attraction between bodies
void simulateGravity(Body *bodies, int numBodies, double dt) {
    for (int i = 0; i < numBodies; i++) {
        for (int j = 0; j < numBodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                    double ax = force * dx / (bodies[i].mass * distance); // acceleration in x
                    double ay = force * dy / (bodies[i].mass * distance); // acceleration in y
                    bodies[i].vx += ax * dt; // update velocity
                    bodies[i].vy += ay * dt; // update velocity
                }
            }
        }
    }

    // Update positions
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

// Function to print the state of the bodies (for debugging)
void printBodies(const Body *bodies, int numBodies) {
    for (int i = 0; i < numBodies; i++) {
        printf("%s: [Position: (%.2f, %.2f) Velocity: (%.2f, %.2f)]\n", 
               bodies[i].name, 
               bodies[i].x, bodies[i].y, 
               bodies[i].vx, bodies[i].vy);
    }
}