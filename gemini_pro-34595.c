//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PLANETS 100
#define G 6.67408e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

Planet planets[MAX_PLANETS];
int num_planets;

void add_planet(double mass, double x, double y, double vx, double vy) {
    if (num_planets == MAX_PLANETS) {
        printf("Error: Maximum number of planets reached.\n");
        return;
    }

    planets[num_planets].mass = mass;
    planets[num_planets].x = x;
    planets[num_planets].y = y;
    planets[num_planets].vx = vx;
    planets[num_planets].vy = vy;

    num_planets++;
}

void update_forces() {
    for (int i = 0; i < num_planets; i++) {
        double fx = 0;
        double fy = 0;

        for (int j = 0; j < num_planets; j++) {
            if (i == j) {
                continue;
            }

            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);

            double f = G * planets[i].mass * planets[j].mass / (r * r);

            fx += f * dx / r;
            fy += f * dy / r;
        }

        planets[i].vx += fx / planets[i].mass * 0.01;
        planets[i].vy += fy / planets[i].mass * 0.01;
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * 0.01;
        planets[i].y += planets[i].vy * 0.01;
    }
}

void draw_scene() {
    // Clear the screen
    printf("\033[2J\033[1;1H");

    // Draw the planets
    for (int i = 0; i < num_planets; i++) {
        printf("o");
    }

    // Flush the output buffer
    fflush(stdout);
}

int main() {
    // Add some planets
    add_planet(1.0, 0.0, 0.0, 0.0, 0.0);
    add_planet(0.5, 1.0, 0.0, 0.0, 0.0);
    add_planet(0.25, 2.0, 0.0, 0.0, 0.0);

    // Simulation loop
    while (1) {
        // Update the forces
        update_forces();

        // Update the positions
        update_positions();

        // Draw the scene
        draw_scene();
    }

    return 0;
}