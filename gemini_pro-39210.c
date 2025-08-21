//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
} Planet;

const double G = 6.674e-11;  // Gravitational constant

int main() {
    // Create a bunch of randomly generated planets
    srand(time(NULL));
    int num_planets = rand() % 10 + 1;
    Planet planets[num_planets];
    for (int i = 0; i < num_planets; i++) {
        planets[i].mass = rand() % 1000;
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
    }

    // Simulate the gravitational forces between the planets
    double dt = 0.01;  // Time step
    int num_steps = 10000;  // Number of simulation steps
    for (int step = 0; step < num_steps; step++) {
        // Calculate the acceleration on each planet due to gravity
        for (int i = 0; i < num_planets; i++) {
            double ax = 0, ay = 0;
            for (int j = 0; j < num_planets; j++) {
                if (i == j) continue;
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (r * r);
                ax += force * dx / r;
                ay += force * dy / r;
            }
            // Update the velocity and position of each planet
            planets[i].x += planets[i].x + ax * dt;
            planets[i].y += planets[i].y + ay * dt;
        }
    }

    // Print the final state of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }
    return 0;
}