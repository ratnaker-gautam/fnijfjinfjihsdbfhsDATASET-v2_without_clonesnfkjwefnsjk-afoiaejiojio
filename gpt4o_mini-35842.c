//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step in seconds
#define NUM_PLANETS 5 // Number of planets

typedef struct {
    char name[20];
    double mass; // in kg
    double x, y; // position coordinates
    double vx, vy; // velocity components
} Planet;

void initialize_planets(Planet planets[]) {
    // Initializing planets with random positions and velocities
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24; // Mass of Earth in kg
    planets[0].x = 0.0; // Starting at center
    planets[0].y = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 0.0;

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 0.64171e24; // Mass of Mars
    planets[1].x = 227.9e9; // Initial position in meters
    planets[1].y = 0;
    planets[1].vx = 0.0; // Starting velocity
    planets[1].vy = 24077; // Velocity in m/s

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24; // Mass of Venus
    planets[2].x = 108.2e9; // Initial position in meters
    planets[2].y = 0;
    planets[2].vx = 0.0;
    planets[2].vy = 35020; // Velocity in m/s

    strcpy(planets[3].name, "Jupiter");
    planets[3].mass = 189.8e24; // Mass of Jupiter
    planets[3].x = 778.5e9; // Initial position in meters
    planets[3].y = 0;
    planets[3].vx = 0.0;
    planets[3].vy = 13070; // Velocity in m/s

    strcpy(planets[4].name, "Saturn");
    planets[4].mass = 568.34e24; // Mass of Saturn
    planets[4].x = 1427e9; // Initial position in meters
    planets[4].y = 0;
    planets[4].vx = 0.0;
    planets[4].vy = 9700; // Velocity in m/s
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return 0; // Prevent division by zero
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_planets(Planet planets[]) {
    double forces[NUM_PLANETS][2] = {0}; // Array to hold net forces on each planet

    // Calculate gravitational forces between planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double force = calculate_gravitational_force(&planets[i], &planets[j]);
                double angle = atan2(planets[j].y - planets[i].y, planets[j].x - planets[i].x);
                forces[i][0] += force * cos(angle); // Force component in x
                forces[i][1] += force * sin(angle); // Force component in y
            }
        }
    }

    // Update velocity and position of each planet based on net forces
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocity
        planets[i].vx += (forces[i][0] / planets[i].mass) * TIME_STEP; // Acceleration = Force/Mass
        planets[i].vy += (forces[i][1] / planets[i].mass) * TIME_STEP;

        // Update position
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void print_planet_states(Planet planets[]) {
    printf("\nPlanet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    int steps = 100; // Number of simulation steps
    for (int i = 0; i < steps; i++) {
        update_planets(planets);
        print_planet_states(planets);
        sleep(1); // Sleep for a while to make it easier to read
    }
    
    return 0;
}