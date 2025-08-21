//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100

typedef struct {
    char name[20];
    double distance_from_sun; // in million km
    double orbit_period;      // in days
    double angular_position;  // in degrees
} Planet;

void initialize_planets(Planet *planets) {
    // Initializing planets with their respective properties
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].orbit_period = 88;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.21;
    planets[1].orbit_period = 225;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].orbit_period = 365;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.92;
    planets[3].orbit_period = 687;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.57;
    planets[4].orbit_period = 4333;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1433.5;
    planets[5].orbit_period = 10759;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2872.5;
    planets[6].orbit_period = 30687;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497.1;
    planets[7].orbit_period = 60190;
}

void update_orbit_positions(Planet *planets, int steps) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        // Updating the angular position based on the steps
        planets[i].angular_position += (360.0 / planets[i].orbit_period) * steps;

        // Ensure angular position is within 0-360 degrees
        if (planets[i].angular_position >= 360.0) {
            planets[i].angular_position -= 360.0;
        }
    }
}

void print_planet_positions(Planet *planets) {
    printf("\n====================\n");
    printf("Current Orbit Positions:\n");
    printf("====================\n");
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf("%s: %.2f degrees (%.2f million km from Sun)\n", 
                planets[i].name, 
                planets[i].angular_position, 
                planets[i].distance_from_sun);
    }
    printf("====================\n\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    
    // Initializing planets
    initialize_planets(planets);

    // Simulation loop
    for (int step = 1; step <= SIMULATION_STEPS; ++step) {
        update_orbit_positions(planets, step);
        
        // Shockingly printing the new positions
        print_planet_positions(planets);
        
        // Simulate a time delay for better visualization (optional)
        // usleep(500000); // Uncomment to add a half-second delay
    }

    return 0;
}