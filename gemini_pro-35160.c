//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

int main() {
    // Initialize planets
    Planet planets[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {0.0000030035, 0.3870987100, 0.0, 0.0, 12.2440}, // Mercury
        {0.0000032298, 0.7233319900, 0.0, 0.0, 10.2220}, // Venus
        {0.0000003000, 1.0000000000, 0.0, 0.0, 9.6550}, // Earth
        {0.0000000955, 1.5236623100, 0.0, 0.0, 8.5080}, // Mars
        {0.0000000286, 5.2027766300, 0.0, 0.0, 4.7490}, // Jupiter
        {0.0000000043, 9.5370703200, 0.0, 0.0, 3.6970}, // Saturn
        {0.0000000025, 19.1891163100, 0.0, 0.0, 2.9940}, // Uranus
        {0.0000000000, 30.0689634800, 0.0, 0.0, 2.6800}, // Neptune
        {0.0000000000, 47.4189422800, 0.0, 0.0, 1.9890} // Pluto
    };

    // Set up simulation parameters
    double G = 6.67408e-11; // Gravitational constant
    double dt = 10000.0; // Time step (in seconds)
    int t = 0; // Current time

    // Simulation loop
    while (t < 10000000) {
        // Calculate gravitational forces between planets
        for (int i = 0; i < 10; i++) {
            for (int j = i + 1; j < 10; j++) {
                double dx = planets[i].x - planets[j].x;
                double dy = planets[i].y - planets[j].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * planets[i].mass * planets[j].mass / (r * r);
                double fx = f * dx / r;
                double fy = f * dy / r;
                planets[i].vx += fx * dt / planets[i].mass;
                planets[i].vy += fy * dt / planets[i].mass;
                planets[j].vx -= fx * dt / planets[j].mass;
                planets[j].vy -= fy * dt / planets[j].mass;
            }
        }

        // Update planet positions and velocities
        for (int i = 0; i < 10; i++) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
        }

        // Print planet positions
        if (t % 100000 == 0) {
            printf("Time: %d\n", t);
            for (int i = 0; i < 10; i++) {
                printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
            }
            printf("\n");
        }

        // Increment time
        t += dt;
    }

    return 0;
}