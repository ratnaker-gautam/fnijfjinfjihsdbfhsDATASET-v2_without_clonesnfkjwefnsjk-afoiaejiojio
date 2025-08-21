//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: shocked
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define DT 0.1        // time step in seconds
#define NUM_PLANETS 5 // number of planets in the simulation
#define MAX_VEL 1000  // maximum velocity in m/s
#define MAX_RAD 1e11  // maximum radius in meters

typedef struct {
    double mass;      // mass in kg
    double x, y;      // position in meters
    double vx, vy;    // velocity in meters/second
} Planet;

// Function to initialize planets with random positions and velocities
void initialize_planets(Planet planets[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 100 + 1) * 1e24; // mass between 1e24kg to 1e26kg
        planets[i].x = (rand() % (int)MAX_RAD) * (rand() % 2 == 0 ? 1 : -1); // random x
        planets[i].y = (rand() % (int)MAX_RAD) * (rand() % 2 == 0 ? 1 : -1); // random y
        planets[i].vx = (rand() % (int)MAX_VEL) * (rand() % 2 == 0 ? 1 : -1); // random x velocity
        planets[i].vy = (rand() % (int)MAX_VEL) * (rand() % 2 == 0 ? 1 : -1); // random y velocity
    }
}

// Function to print the current state of the planets
void print_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Mass = %e kg, Position = (%e, %e), Velocity = (%e, %e)\n", 
               i, planets[i].mass, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}

// Function to update the velocity and position of planets due to gravity
void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double ax = 0.0, ay = 0.0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x; // vector component x
                double dy = planets[j].y - planets[i].y; // vector component y
                double distance = sqrt(dx * dx + dy * dy);
                if (distance == 0) continue; // prevent division by zero

                // Calculate gravitational acceleration
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                ax += force * (dx / distance) / planets[i].mass; // acceleration in x
                ay += force * (dy / distance) / planets[i].mass; // acceleration in y
            }
        }

        // Update velocity and position of the planet
        planets[i].vx += ax * DT;
        planets[i].vy += ay * DT;
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    printf("Initial state of planets:\n");
    print_planets(planets);

    // Simulation loop
    for (int t = 0; t < 100; t++) {
        update_planets(planets);
        printf("State after %d seconds:\n", (int)(t * DT));
        print_planets(planets);
    }

    return 0;
}