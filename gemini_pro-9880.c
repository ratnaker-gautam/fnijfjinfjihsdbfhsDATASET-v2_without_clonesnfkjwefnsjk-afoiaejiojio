//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 0.005 // Timestep (s)
#define MASS_MIN 1e21 // Minimum planet mass (kg)
#define MASS_MAX 1e24 // Maximum planet mass (kg)
#define RADIUS_MIN 1e5 // Minimum planet radius (m)
#define RADIUS_MAX 1e7 // Maximum planet radius (m)
#define NUM_PLANETS 10 // Number of planets

typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

void init_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = MASS_MIN + (double)rand() / (RAND_MAX / (MASS_MAX - MASS_MIN));
        planets[i].radius = RADIUS_MIN + (double)rand() / (RAND_MAX / (RADIUS_MAX - RADIUS_MIN));
        planets[i].x = (double)rand() / (RAND_MAX / 1e12);
        planets[i].y = (double)rand() / (RAND_MAX / 1e12);
        planets[i].vx = (double)rand() / (RAND_MAX / 100);
        planets[i].vy = (double)rand() / (RAND_MAX / 100);
    }
}

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            double ax = force * dx / r;
            double ay = force * dy / r;
            planets[i].vx += ax * DT;
            planets[i].vy += ay * DT;
            planets[j].vx -= ax * DT;
            planets[j].vy -= ay * DT;
        }
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

void draw_planets(Planet *planets) {
    printf("Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("  Planet %d: mass = %.2e kg, radius = %.2e m, x = %.2e m, y = %.2e m, vx = %.2e m/s, vy = %.2e m/s\n",
            i + 1, planets[i].mass, planets[i].radius, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    init_planets(planets);

    for (int i = 0; i < 1000; i++) {
        update_positions(planets);
    }

    draw_planets(planets);

    return 0;
}