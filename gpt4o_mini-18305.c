//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100

typedef struct {
    char name[20];
    float distance_from_sun; // in million km
    float size;              // diameter in km
    float orbital_period;    // in Earth years
    float angle;             // current angle in degrees
} Planet;

// Function to initialize planet data
void initialize_planets(Planet planets[]) {
    // Initialize each planet with their properties
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].size = 4.88;
    planets[0].orbital_period = 0.241;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].size = 12.1;
    planets[1].orbital_period = 0.615;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].size = 12.742;
    planets[2].orbital_period = 1.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].size = 6.779;
    planets[3].orbital_period = 1.881;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.5;
    planets[4].size = 139,.820;
    planets[4].orbital_period = 11.86;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1427;
    planets[5].size = 116.46;
    planets[5].orbital_period = 29.46;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].size = 50.724;
    planets[6].orbital_period = 84.01;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497.1;
    planets[7].size = 49.244;
    planets[7].orbital_period = 164.8;
}

// Function to simulate the movement of planets
void simulate_orbit(Planet planets[]) {
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Simulation Step: %d\n", step + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            // Update the planet's angle based on its orbital period
            planets[i].angle += (360 / (planets[i].orbital_period * 365.25)) * (step + 1);
            if (planets[i].angle >= 360.0) {
                planets[i].angle -= 360.0;
            }

            // Calculate the position during orbit
            float x = planets[i].distance_from_sun * cos(planets[i].angle * M_PI / 180);
            float y = planets[i].distance_from_sun * sin(planets[i].angle * M_PI / 180);

            // Display the position of the planets
            printf("%s: Position (%.2f, %.2f) Distance from Sun: %.2f million km\n",
                   planets[i].name, x, y, planets[i].distance_from_sun);
        }
        printf("\n");
        usleep(500000); // Sleep for half a second for better visualization
    }
}

int main() {
    // Create an array of planets
    Planet planets[NUM_PLANETS];

    // Initialize the planets' data
    initialize_planets(planets);

    // Start the simulation
    printf("Welcome to the Solar System Simulation!\n");
    simulate_orbit(planets);

    return 0;
}