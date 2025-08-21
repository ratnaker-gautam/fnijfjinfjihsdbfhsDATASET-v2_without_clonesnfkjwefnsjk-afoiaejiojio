//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 0.01 // Time step
#define N 1000 // Number of planets

typedef struct {
    double m; // Mass
    double x; // X-coordinate
    double y; // Y-coordinate
    double vx; // X-velocity
    double vy; // Y-velocity
} planet;

planet planets[N];

void initPlanets() {
    for (int i = 0; i < N; i++) {
        planets[i].m = (double)rand() / RAND_MAX * 1000; // Random mass
        planets[i].x = (double)rand() / RAND_MAX * 10000; // Random x-coordinate
        planets[i].y = (double)rand() / RAND_MAX * 10000; // Random y-coordinate
        planets[i].vx = (double)rand() / RAND_MAX * 100; // Random x-velocity
        planets[i].vy = (double)rand() / RAND_MAX * 100; // Random y-velocity
    }
}

void updatePlanets() {
    for (int i = 0; i < N; i++) {
        double fx = 0; // Net force in x-direction
        double fy = 0; // Net force in y-direction
        for (int j = 0; j < N; j++) {
            if (i == j) continue; // Skip self-interaction
            double dx = planets[j].x - planets[i].x; // X-distance between planets
            double dy = planets[j].y - planets[i].y; // Y-distance between planets
            double r = sqrt(dx * dx + dy * dy); // Distance between planets
            double F = G * planets[i].m * planets[j].m / (r * r); // Gravitational force
            fx += F * dx / r; // X-component of force
            fy += F * dy / r; // Y-component of force
        }
        planets[i].vx += fx * DT / planets[i].m; // Update x-velocity
        planets[i].vy += fy * DT / planets[i].m; // Update y-velocity
        planets[i].x += planets[i].vx * DT; // Update x-coordinate
        planets[i].y += planets[i].vy * DT; // Update y-coordinate
    }
}

void drawPlanets() {
    for (int i = 0; i < N; i++) {
        printf("%lf %lf\n", planets[i].x, planets[i].y); // Print planet coordinates
    }
}

int main() {
    initPlanets(); // Initialize planets
    for (int i = 0; i < 10000; i++) { // Run simulation for 10000 time steps
        updatePlanets(); // Update planets
        drawPlanets(); // Draw planets
    }
    return 0;
}