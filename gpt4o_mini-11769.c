//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Universal gravitational constant
#define TIME_STEP 1 // Time step for simulation (in seconds)
#define WIDTH 800
#define HEIGHT 600
#define NUM_PLANETS 3

// Structure to represent a planet
typedef struct {
    char name[30];
    double mass; // in kg
    double x;    // position
    double y; 
    double vx;   // velocity
    double vy;   
} Planet;

// Function prototypes
void initialize_planets(Planet planets[]);
void update_planet_positions(Planet planets[]);
void compute_gravitational_forces(Planet planets[]);
void print_planet_status(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    
    initialize_planets(planets);
    
    for (int i = 0; i < 100; i++) { // Run the simulation for 100 time steps
        compute_gravitational_forces(planets);
        update_planet_positions(planets);
        print_planet_status(planets);
        usleep(100000); // Sleep for a short duration for visualization
    }

    return 0;
}

// Initialize planet properties
void initialize_planets(Planet planets[]) {
    // Planet 1: Earth
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].x = 400; // arbitrary position in space
    planets[0].y = 300;
    planets[0].vx = 0;
    planets[0].vy = 0;

    // Planet 2: Mars
    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.4171e23; // kg
    planets[1].x = 600; // arbitrary position in space
    planets[1].y = 400;
    planets[1].vx = 0;
    planets[1].vy = 0;

    // Planet 3: Jupiter
    strcpy(planets[2].name, "Jupiter");
    planets[2].mass = 1.898e27; // kg
    planets[2].x = 200; // arbitrary position in space
    planets[2].y = 100;
    planets[2].vx = 0;
    planets[2].vy = 0;
}

// Update the positions of the planets based on their velocities
void update_planet_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

// Compute gravitational forces between planets and update their velocities
void compute_gravitational_forces(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);

                // Calculate acceleration
                double ax = force * dx / distance / planets[i].mass;
                double ay = force * dy / distance / planets[i].mass;

                // Update velocities
                planets[i].vx += ax * TIME_STEP;
                planets[i].vy += ay * TIME_STEP;
            }
        }
    }
}

// Print the status of the planets to the console
void print_planet_status(const Planet planets[]) {
    printf("Planet Status:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%.2f, %.2f), Velocity(%.2f, %.2f)\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("-------------------------\n");
}