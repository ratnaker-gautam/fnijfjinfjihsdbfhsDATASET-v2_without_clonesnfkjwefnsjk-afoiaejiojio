//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_SECONDS 60

typedef struct {
    const char *name;
    double distance_from_sun; // in million km
    double orbital_period;     // in earth days
    double angle;              // current angle from the sun in degrees
    double speed;              // in degrees per day
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet) {"Mercury", 57.9, 88.0, 0.0, 360.0 / 88.0};
    planets[1] = (Planet) {"Venus", 108.2, 225.0, 0.0, 360.0 / 225.0};
    planets[2] = (Planet) {"Earth", 149.6, 365.0, 0.0, 360.0 / 365.0};
    planets[3] = (Planet) {"Mars", 227.9, 687.0, 0.0, 360.0 / 687.0};
    planets[4] = (Planet) {"Jupiter", 778.3, 4331.0, 0.0, 360.0 / 4331.0};
    planets[5] = (Planet) {"Saturn", 1427.0, 10747.0, 0.0, 360.0 / 10747.0};
    planets[6] = (Planet) {"Uranus", 2871.0, 30688.0, 0.0, 360.0 / 30688.0};
    planets[7] = (Planet) {"Neptune", 4497.1, 60200.0, 0.0, 360.0 / 60200.0};
}

void update_planet_positions(Planet planets[], int days) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].angle += planets[i].speed * days;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void display_solar_system(Planet planets[]) {
    system("clear"); // Clear the console output for better visibility
    printf("Solar System Simulation\n");
    printf("=========================\n");
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf("Planet: %s\n", planets[i].name);
        printf("Distance from Sun: %.2f million km\n", planets[i].distance_from_sun);
        printf("Current Angle from Sun: %.2f degrees\n", planets[i].angle);
        printf("Orbital Period: %.2f days\n\n", planets[i].orbital_period);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int i = 0; i < SIMULATION_SECONDS; ++i) {
        update_planet_positions(planets, 1); // Update for 1 day
        display_solar_system(planets);
        usleep(500000); // Sleep for 0.5 seconds for visualization
    }

    return 0;
}