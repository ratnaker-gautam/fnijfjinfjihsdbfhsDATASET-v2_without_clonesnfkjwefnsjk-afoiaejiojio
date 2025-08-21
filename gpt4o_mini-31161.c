//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets in simulation
#define TIME_STEP 1000 // Time step in milliseconds
#define SIMULATION_TIME 60000 // Total time for simulation in milliseconds

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double x; // Current x position
    double y; // Current y position
    double vx; // Current x velocity
    double vy; // Current y velocity
} Planet;

void initialize_planets(Planet planets[]) {
    // Simple initialization of planets with random positions and velocities
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].radius = 6.371e6; // meters
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 29.78e3; // Earth's velocity around the sun in m/s

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 0.64171e24; // kg
    planets[1].radius = 3.3895e6; // meters
    planets[1].x = 227.9e9;
    planets[1].y = 0.0;
    planets[1].vx = 0.0;
    planets[1].vy = 24.077e3; // Mars' velocity around the sun in m/s

    // Initialize other planets
    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24; // kg
    planets[2].radius = 6.0518e6; // meters
    planets[2].x = 108.2e9;
    planets[2].y = 0.0;
    planets[2].vx = 0.0;
    planets[2].vy = 35.02e3; // Venus' velocity in m/s

    strcpy(planets[3].name, "Jupiter");
    planets[3].mass = 1.8982e27; // kg
    planets[3].radius = 6.9911e7; // meters
    planets[3].x = 778.5e9;
    planets[3].y = 0.0;
    planets[3].vx = 0.0;
    planets[3].vy = 13.07e3; // Jupiter's velocity in m/s

    strcpy(planets[4].name, "Saturn");
    planets[4].mass = 5.6834e26; // kg
    planets[4].radius = 5.8232e7; // meters
    planets[4].x = 1433.5e9;
    planets[4].y = 0.0;
    planets[4].vx = 0.0;
    planets[4].vy = 9.69e3; // Saturn's velocity in m/s
}

void calculate_gravitational_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    double distance_x = p2->x - p1->x;
    double distance_y = p2->y - p1->y;
    double distance = sqrt(distance_x * distance_x + distance_y * distance_y);
    double force = (G * p1->mass * p2->mass) / (distance * distance);

    *fx += force * (distance_x / distance);
    *fy += force * (distance_y / distance);
}

void update_planet_position(Planet *planet, double fx, double fy, double dt) {
    // Update velocity
    planet->vx += (fx / planet->mass) * dt;
    planet->vy += (fy / planet->mass) * dt;

    // Update position
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
}

void run_simulation() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    int iterations = SIMULATION_TIME / TIME_STEP;
    for (int i = 0; i < iterations; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            double fx = 0.0, fy = 0.0;

            for (int k = 0; k < NUM_PLANETS; k++) {
                if (j != k) {
                    calculate_gravitational_force(&planets[j], &planets[k], &fx, &fy);
                }
            }
            update_planet_position(&planets[j], fx, fy, TIME_STEP / 1000.0);
        }
        
        printf("Time: %d ms\n", (i + 1) * TIME_STEP);
        for (int j = 0; j < NUM_PLANETS; j++) {
            printf("%s - Position: (%.2e, %.2e) m, Velocity: (%.2e, %.2e) m/s\n",
                    planets[j].name, planets[j].x, planets[j].y, planets[j].vx, planets[j].vy);
        }
        printf("\n");
        usleep(TIME_STEP * 1000); // sleep for the time step in microseconds
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    run_simulation();
    return 0;
}