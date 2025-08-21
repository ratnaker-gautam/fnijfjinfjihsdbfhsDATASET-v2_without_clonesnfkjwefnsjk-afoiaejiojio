//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in m^3 kg^-1 s^-2

typedef struct {
    double mass;     // Mass in kg
    double x;        // X-coordinate in m
    double y;        // Y-coordinate in m
    double vx;       // Velocity in the x-direction in m/s
    double vy;       // Velocity in the y-direction in m/s
} Planet;

int main() {
    // Define an array of planets
    Planet planets[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, 1e11, 0, 0, 29783}, // Earth
        {7.348e22, 2e11, 0, 0, 1267}, // Mars
        {3.302e23, 8e10, 0, 0, 680}, // Jupiter
        {1.085e24, 1.5e11, 0, 0, 969}, // Saturn
    };

    // Calculate the force between each pair of planets
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (distance * distance);
            double fx_ij = force * dx / distance;
            double fy_ij = force * dy / distance;
            planets[i].vx += fx_ij / planets[i].mass * 86400;
            planets[i].vy += fy_ij / planets[i].mass * 86400;
            planets[j].vx -= fx_ij / planets[j].mass * 86400;
            planets[j].vy -= fy_ij / planets[j].mass * 86400;
        }
    }

    // Update the positions of the planets
    for (int i = 0; i < 5; i++) {
        planets[i].x += planets[i].vx * 86400;
        planets[i].y += planets[i].vy * 86400;
    }

    // Print the positions of the planets after one day
    printf("Positions of the planets after one day:\n");
    for (int i = 0; i < 5; i++) {
        printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
    }

    return 0;
}