//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets in the simulation

typedef struct {
    char name[20];
    double mass; // Mass in kg
    double distance; // Distance from sun in meters
} Planet;

void initialize_planets(Planet planets[]);
double compute_gravitational_force(Planet planet);
void display_planet_info(const Planet planet, double force);

int main() {
    srand(time(NULL)); // Seed for random number generation
    Planet planets[NUM_PLANETS];

    // Initialize planets with random mass and distance
    initialize_planets(planets);

    // Compute and display the gravitational force for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        double force = compute_gravitational_force(planets[i]);
        display_planet_info(planets[i], force);
    }

    return 0;
}

// Function to initialize planets with random masses and distances
void initialize_planets(Planet planets[]) {
    // Predefined planet names
    const char *names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter"};

    for (int i = 0; i < NUM_PLANETS; i++) {
        // Assign a name
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        // Assign a random mass between 3e+20 and 2e+27 kg
        planets[i].mass = (rand() % 70 + 3) * 1e+20; // random mass
        // Assign a random distance from sun (10^10 to 10^12 meters)
        planets[i].distance = (rand() % 990 + 10) * 1e+10; // random distance
    }
}

// Function to compute gravitational force between the sun and a planet
double compute_gravitational_force(Planet planet) {
    const double sun_mass = 1.989e+30; // Mass of the sun in kg
    return (G * sun_mass * planet.mass) / (planet.distance * planet.distance);
}

// Function to display planet information and calculated force
void display_planet_info(const Planet planet, double force) {
    printf("Planet: %s\n", planet.name);
    printf("Mass: %.2e kg\n", planet.mass);
    printf("Distance from the sun: %.2e m\n", planet.distance);
    printf("Gravitational force exerted by the sun: %.2e N\n", force);
    printf("--------------------------------------------------\n");
}