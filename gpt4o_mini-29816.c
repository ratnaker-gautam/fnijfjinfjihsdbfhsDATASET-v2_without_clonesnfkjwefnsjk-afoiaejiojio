//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
#define TIME_STEP 0.01
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // X-position
    double y;    // Y-position
    double vx;   // X-velocity
    double vy;   // Y-velocity
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with respective position, mass and velocity
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].mass = 4.867e24;
    planets[1].x = 1.0e11;
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 3.5e4;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].mass = 5.972e24;
    planets[2].x = 1.5e11;
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 2.9e4;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].mass = 6.417e23;
    planets[3].x = 2.0e11;
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 2.4e4;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].x = 7.8e11;
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 1.3e4;
}

void calculate_gravitational_force(Planet* p1, Planet* p2, double* fx, double* fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero

    double force = G * p1->mass * p2->mass / (distance * distance);
    *fx += force * (dx / distance);
    *fy += force * (dy / distance);
}

void update_planet_positions(Planet planets[]) {
    double fx[NUM_PLANETS] = {0};
    double fy[NUM_PLANETS] = {0};

    // Calculate forces on each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                calculate_gravitational_force(&planets[i], &planets[j], &fx[i], &fy[i]);
            }
        }
    }

    // Update positions and velocities
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx += fx[i] / planets[i].mass * TIME_STEP;
        planets[i].vy += fy[i] / planets[i].mass * TIME_STEP;
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void display_positions(const Planet planets[]) {
    printf("\nCurrent Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s -> X: %.2e, Y: %.2e\n", planets[i].name, planets[i].x, planets[i].y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    double total_time = 5.0 * 365.25 * 24 * 3600; // simulate for 5 years
    for (double time = 0; time < total_time; time += TIME_STEP) {
        update_planet_positions(planets);
        if ((int)(time / TIME_STEP) % 1000 == 0) { // Display every 1000 steps
            display_positions(planets);
        }
    }

    return 0;
}