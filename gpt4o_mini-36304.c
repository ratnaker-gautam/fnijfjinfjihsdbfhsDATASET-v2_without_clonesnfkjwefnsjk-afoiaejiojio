//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5 // Number of planets in our simulation
#define TIME_STEP 60 // Time step for the simulation in seconds

typedef struct {
    char name[20];
    double mass; // in kilograms
    double x, y; // position in meters
    double vx, vy; // velocity in meters/second
} Planet;

void init_planets(Planet planets[]);
void update_positions(Planet planets[], double dt);
void calculate_gravitational_forces(Planet planets[]);
void print_planets(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    init_planets(planets);

    for (int t = 0; t < 3600; t += TIME_STEP) { // Simulate for one hour
        calculate_gravitational_forces(planets);
        update_positions(planets, TIME_STEP);
        print_planets(planets);
        printf("Time: %d seconds\n", t);
        sleep(1); // Wait for a second for visualization (remove in production)
    }

    return 0;
}

void init_planets(Planet planets[]) {
    // Initializing some planets with arbitrary values
    Planet p1 = {"Mercury", 3.3011e23, 5.791e10, 0, 0, 47.87e3}; // Close to the sun
    Planet p2 = {"Venus", 4.8675e24, 1.082e11, 0, 0, 35.02e3};
    Planet p3 = {"Earth", 5.972e24, 1.496e11, 0, 0, 29.78e3};
    Planet p4 = {"Mars", 6.4171e23, 2.279e11, 0, 0, 24.07e3};
    Planet p5 = {"Jupiter", 1.8982e27, 7.785e11, 0, 0, 13.07e3};

    planets[0] = p1;
    planets[1] = p2;
    planets[2] = p3;
    planets[3] = p4;
    planets[4] = p5;
}

void calculate_gravitational_forces(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                // update velocities based on gravitational force
                planets[i].vx += (force / planets[i].mass) * (dx / distance) * TIME_STEP;
                planets[i].vy += (force / planets[i].mass) * (dy / distance) * TIME_STEP;
            }
        }
    }
}

void update_positions(Planet planets[], double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void print_planets(const Planet planets[]) {
    printf("Planet positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s -> Position: (%.2e, %.2e) | Velocity: (%.2f, %.2f)\n", 
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}