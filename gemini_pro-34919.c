//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: immersive
/* Immersive Simulation of the Solar System */

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Planet and Sun Properties
typedef struct {
    double mass;         // Mass (kg)
    double radius;       // Radius (km)
    double color[3];     // RGB color (0-255)
     double x, y, z;    // Initial position (km)
    double vx, vy, vz;   // Initial velocity (km/s)
} CelestialBody;

// Gravitational Constant
const double G = 6.674e-11;   // N m^2 kg^-2

// Initialize the Solar System
void initSolarSystem(CelestialBody* bodies) {
    // Sun
    bodies[0] = (CelestialBody) {
        .mass = 1.98892e30,
        .radius = 696342,
        .color = {255, 215, 0},
        .x = 0, .y = 0, .z = 0,
        .vx = 0, .vy = 0, .vz = 0
    };

    // Inner Planets
    bodies[1] = (CelestialBody) {
        .mass = 3.3011e23,
        .radius = 2439.7,
        .color = {205, 205, 205},
        .x = 57.9e6, .y = 0, .z = 0,
        .vx = 0, .vy = 14.9, .vz = 0
    }; // Earth

    bodies[2] = (CelestialBody) {
        .mass = 4.8605e24,
        .radius = 6051.8,
        .color = {255, 165, 0},
        .x = 108.2e6, .y = 0, .z = 0,
        .vx = 0, .vy = 11.7, .vz = 0
    }; // Saturn

    bodies[3] = (CelestialBody) {
        .mass = 5.972e24,
        .radius = 6378.1,
        .color = {0, 0, 255},
        .x = 149.6e6, .y = 0, .z = 0,
        .vx = 0, .vy = 10.0, .vz = 0
    }; // Jupiter

    // Outer Planets
    bodies[4] = (CelestialBody) {
        .mass = 86.832e24,
        .radius = 25362,
        .color = {139, 69, 19},
        .x = 778.5e6, .y = 0, .z = 0,
        .vx = 0, .vy = 6.0, .vz = 0
    }; // Mars

    bodies[5] = (CelestialBody) {
        .mass = 102.413e24,
        .radius = 24764,
        .color = {255, 20, 147},
        .x = 1427e6, .y = 0, .z = 0,
        .vx = 0, .vy = 5.2, .vz = 0
    }; // Uranus

    bodies[6] = (CelestialBody) {
        .mass = 285.886e24,
        .radius = 69911,
        .color = {0, 128, 128},
        .x = 2875e6, .y = 0, .z = 0,
        .vx = 0, .vy = 4.8, .vz = 0
    }; // Neptune
}

// Calculate Gravitational Force
void calcGravForce(CelestialBody* bodies, int i, int j) {
    double dx = bodies[j].x - bodies[i].x;
    double dy = bodies[j].y - bodies[i].y;
    double dz = bodies[j].z - bodies[i].z;
    double dist = sqrt(dx*dx + dy*dy + dz*dz);
    double force = G * bodies[i].mass * bodies[j].mass / (dist * dist);
    double fx = force * dx / dist;
    double fy = force * dy / dist;
    double fz = force * dz / dist;
    bodies[i].vx += fx / bodies[i].mass;
    bodies[i].vy += fy / bodies[i].mass;
    bodies[i].vz += fz / bodies[i].mass;
}

// Update Positions and Velocities
void update(CelestialBody* bodies, int numBodies, double dt) {
    // Calculate Gravitational Forces
    for (int i = 0; i < numBodies; i++) {
        for (int j = 0; j < numBodies; j++) {
            if (i != j) {
                calcGravForce(bodies, i, j);
            }
        }
    }

    // Update Positions and Velocities
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

// Project Coordinates to 2D for Display
void project2D(CelestialBody* bodies, int numBodies, double scale) {
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x = scale * bodies[i].x / (bodies[i].z + 1);
        bodies[i].y = scale * bodies[i].y / (bodies[i].z + 1);
    }
}

// Display Solar System
void displaySolarSystem(CelestialBody* bodies, int numBodies) {
    // Clear Screen
    printf("\033[2J");

    // Draw Planets and Sun
    for (int i = 0; i < numBodies; i++) {
        printf("\033[38;2;%d;%d;%dm",
            (int) bodies[i].color[0], (int) bodies[i].color[1], (int) bodies[i].color[2]);
        printf("  %.2f %.2f  ", bodies[i].x, bodies[i].y);
        printf("\033[0m");
    }

    // Flush Output
    fflush(stdout);
}

// Main Function
int main() {
    // Initialize Solar System
    const int numBodies = 7;
    CelestialBody bodies[numBodies];
    initSolarSystem(bodies);

    // Simulation Parameters
    double dt = 60 * 60;    // Time step (1 hour)
    double scale = 1e-10;   // Scale factor for 2D projection

    // Simulation Loop
    while (1) {
        // Update Positions and Velocities
        update(bodies, numBodies, dt);

        // Project Coordinates to 2D
        project2D(bodies, numBodies, scale);

        // Display Solar System
        displaySolarSystem(bodies, numBodies);

        // Sleep for 100 milliseconds
        usleep(100000);
    }

    return 0;
}