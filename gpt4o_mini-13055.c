//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_INTERVAL 0.1 // Update interval in seconds
#define PLANET_COUNT 5 // Number of planets in simulation

typedef struct {
    double mass; // in kg
    double x, y; // Position in 2D space
    double vx, vy; // Velocity in 2D space
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){5.972e24, 0, 0, 0, 0}; // Earth
    planets[1] = (Planet){7.348e22, 384400000, 0, 0, 1022}; // Moon
    planets[2] = (Planet){6.419e23, 227.9e9, 0, 0, 24143}; // Mars
    planets[3] = (Planet){1.989e30, 1.496e11, 0, 0, 0}; // Sun
    planets[4] = (Planet){3.301e23, 57.91e9, 0, 0, 47780}; // Mercury
}

// Function to compute the gravitational force
void computeGravitationalForce(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero

    double forceMagnitude = (G * p1->mass * p2->mass) / (distance * distance);
    *fx += forceMagnitude * (dx / distance);
    *fy += forceMagnitude * (dy / distance);
}

// Function to update planet positions based on calculated forces
void updatePositions(Planet planets[]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        double fx = 0, fy = 0;
        for (int j = 0; j < PLANET_COUNT; j++) {
            if (i != j) {
                double fxi = 0, fyj = 0;
                computeGravitationalForce(&planets[i], &planets[j], &fxi, &fyj);
                fx += fxi;
                fy += fyj;
            }
        }
        // Update velocities
        planets[i].vx += fx / planets[i].mass * TIME_INTERVAL;
        planets[i].vy += fy / planets[i].mass * TIME_INTERVAL;
        
        // Update positions
        planets[i].x += planets[i].vx * TIME_INTERVAL;
        planets[i].y += planets[i].vy * TIME_INTERVAL;
    }
}

void printPlanets(const Planet planets[]) {
    system("clear");
    for (int i = 0; i < PLANET_COUNT; i++) {
        if (planets[i].mass == 5.972e24) {
            printf("\033[32m"); // Green for Earth
            printf("E ");
        } else if (planets[i].mass == 7.348e22) {
            printf("\033[37m"); // White for Moon
            printf("M ");
        } else if (planets[i].mass == 6.419e23) {
            printf("\033[31m"); // Red for Mars
            printf("Ma ");
        } else if (planets[i].mass == 1.989e30) {
            printf("\033[33m"); // Yellow for Sun
            printf("S ");
        } else if (planets[i].mass == 3.301e23) {
            printf("\033[34m"); // Blue for Mercury
            printf("Me ");
        }
    }
    printf("\033[0m\n"); // Reset colors
}

int main() {
    Planet planets[PLANET_COUNT];
    initializePlanets(planets);

    while (1) {
        printPlanets(planets);
        updatePositions(planets);
        usleep((int)(TIME_INTERVAL * 1e6)); // Sleep to maintain the time interval
    }

    return 0;
}