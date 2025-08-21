//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 1.0  // Time step for the simulation (in seconds)
#define NUM_PLANETS 3  // Number of planets in the simulation

typedef struct {
    char name[20];
    double mass;      // in kilograms
    double x;         // Position in meters
    double y;         // Position in meters
    double vx;        // Velocity in meters/second
    double vy;        // Velocity in meters/second
} Planet;

void initialize_planets(Planet planets[], int num);
void update_positions(Planet planets[], int num);
void compute_gravitational_forces(Planet planets[], int num);
void print_state(Planet planets[], int num, int step);

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets, NUM_PLANETS);

    int steps = 100;  // Number of simulation steps
    for (int i = 0; i < steps; i++) {
        compute_gravitational_forces(planets, NUM_PLANETS);
        update_positions(planets, NUM_PLANETS);
        print_state(planets, NUM_PLANETS, i);
    }

    return 0;
}

void initialize_planets(Planet planets[], int num) {
    // Initialize planets with arbitrary values
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].x = 0;            // m
    planets[0].y = 0;            // m
    planets[0].vx = 0;           // m/s
    planets[0].vy = 0;           // m/s

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.4171e23; // kg
    planets[1].x = 2.279e11;     // m
    planets[1].y = 0;            // m
    planets[1].vx = 0;           // m/s
    planets[1].vy = 24000;       // m/s

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24; // kg
    planets[2].x = 1.082e11;     // m
    planets[2].y = 0;            // m
    planets[2].vx = 0;           // m/s
    planets[2].vy = 35000;       // m/s
}

void compute_gravitational_forces(Planet planets[], int num) {
    for (int i = 0; i < num; i++) {
        double fx = 0.0, fy = 0.0;
        for (int j = 0; j < num; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                fx += force * (dx / distance);
                fy += force * (dy / distance);
            }
        }
        planets[i].vx += fx / planets[i].mass * TIME_STEP;
        planets[i].vy += fy / planets[i].mass * TIME_STEP;
    }
}

void update_positions(Planet planets[], int num) {
    for (int i = 0; i < num; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void print_state(Planet planets[], int num, int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < num; i++) {
        printf("  Planet %s: Position (%.2e, %.2e) m, Velocity (%.2e, %.2e) m/s\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}