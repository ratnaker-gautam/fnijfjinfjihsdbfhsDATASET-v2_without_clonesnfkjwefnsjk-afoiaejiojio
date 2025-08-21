//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 1000 // Simulation timestep (seconds)
#define N 100 // Number of planets
#define W 1000 // Universe width (meters)
#define H 1000 // Universe height (meters)

typedef struct {
    double x, y; // Position (meters)
    double vx, vy; // Velocity (meters per second)
    double m; // Mass (kilograms)
} Planet;

Planet planets[N];

void initPlanets() {
    for (int i = 0; i < N; i++) {
        planets[i].x = (double)rand() / RAND_MAX * W;
        planets[i].y = (double)rand() / RAND_MAX * H;
        planets[i].vx = (double)rand() / RAND_MAX * 100;
        planets[i].vy = (double)rand() / RAND_MAX * 100;
        planets[i].m = (double)rand() / RAND_MAX * 1000;
    }
}

void updatePlanets() {
    for (int i = 0; i < N; i++) {
        // Calculate the net force on planet i
        double fx = 0, fy = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r2 = dx * dx + dy * dy;
            double r = sqrt(r2);
            double f = G * planets[i].m * planets[j].m / r2;
            fx += f * dx / r;
            fy += f * dy / r;
        }

        // Update the velocity and position of planet i
        planets[i].vx += fx / planets[i].m * DT;
        planets[i].vy += fy / planets[i].m * DT;
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;

        // Check if the planet has left the universe
        if (planets[i].x < 0 || planets[i].x > W || planets[i].y < 0 || planets[i].y > H) {
            planets[i].x = (double)rand() / RAND_MAX * W;
            planets[i].y = (double)rand() / RAND_MAX * H;
        }
    }
}

void drawPlanets() {
    for (int i = 0; i < N; i++) {
        printf("Planet %d: (%lf, %lf)\n", i, planets[i].x, planets[i].y);
    }
}

int main() {
    initPlanets();

    for (int i = 0; i < 10000; i++) {
        updatePlanets();
        drawPlanets();
    }

    return 0;
}