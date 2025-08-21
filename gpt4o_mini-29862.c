//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Time step for updates
#define NUM_PLANETS 5 // Number of planets

typedef struct {
    char name[20];
    double mass; // in kg
    double x, y; // Position in meters
    double vx, vy; // Velocity in m/s
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    // Initialize planets with random positions and velocities
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24;
    planets[0].x = 0.0; planets[0].y = 0.0;
    planets[0].vx = 0.0; planets[0].vy = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 6.39e23;
    planets[1].x = 2.279e11; planets[1].y = 0.0; // 227.9 million km from the sun
    planets[1].vx = 0.0; planets[1].vy = 24100.0; // velocity in m/s

    snprintf(planets[2].name, sizeof(planets[2].name), "Venus");
    planets[2].mass = 4.867e24;
    planets[2].x = 1.082e11; planets[2].y = 0.0; // 108.2 million km from the sun
    planets[2].vx = 0.0; planets[2].vy = 35000.0; // velocity in m/s

    snprintf(planets[3].name, sizeof(planets[3].name), "Jupiter");
    planets[3].mass = 1.898e27;
    planets[3].x = 7.785e11; planets[3].y = 0.0; // 778.5 million km from the sun
    planets[3].vx = 0.0; planets[3].vy = 13000.0; // velocity in m/s

    snprintf(planets[4].name, sizeof(planets[4].name), "Saturn");
    planets[4].mass = 5.683e26;
    planets[4].x = 1.429e12; planets[4].y = 0.0; // 1.429 billion km from the sun
    planets[4].vx = 0.0; planets[4].vy = 9700.0; // velocity in m/s
}

void updatePositions() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void calculateForces() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            if (distance == 0) continue; // Avoid division by zero

            double force = G * planets[i].mass * planets[j].mass / (distance * distance);

            double fx = force * (dx / distance);
            double fy = force * (dy / distance);

            planets[i].vx += (fx / planets[i].mass) * TIME_STEP;
            planets[i].vy += (fy / planets[i].mass) * TIME_STEP;
            planets[j].vx -= (fx / planets[j].mass) * TIME_STEP;
            planets[j].vy -= (fy / planets[j].mass) * TIME_STEP;
        }
    }
}

void printPositions() {
    printf("Planet Positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2lf, %.2lf)\n", planets[i].name, planets[i].x, planets[i].y);
    }
    printf("\n");
}

int main() {
    initializePlanets();
    
    printf("Starting Gravity Simulation...\n");

    for (int step = 0; step < 100; step++) {
        calculateForces();
        updatePositions();
        printPositions();
        usleep(100000); // Sleep for 0.1 seconds
    }

    printf("Simulation Finished.\n");

    return 0;
}