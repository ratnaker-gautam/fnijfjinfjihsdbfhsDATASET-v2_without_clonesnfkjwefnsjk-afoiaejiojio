//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100

typedef struct {
    const char *name;
    float distance; // Distance from the sun in millions of kilometers
    float orbital_period; // Orbital period in Earth years
    float angle; // Current angle in degrees
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.91, 0.241, 0};
    planets[1] = (Planet){"Venus", 108.21, 0.615, 0};
    planets[2] = (Planet){"Earth", 149.6, 1.0, 0};
    planets[3] = (Planet){"Mars", 227.92, 1.881, 0};
    planets[4] = (Planet){"Jupiter", 778.57, 11.86, 0};
    planets[5] = (Planet){"Saturn", 1433.5, 29.46, 0};
    planets[6] = (Planet){"Uranus", 2872.5, 84.01, 0};
    planets[7] = (Planet){"Neptune", 4497.1, 164.8, 0};
}

void update_orbit(Planet *planet) {
    planet->angle += (360.0 / (planet->orbital_period * 365)) * (365.0 / SIMULATION_STEPS);
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

void display_solar_system(const Planet planets[]) {
    printf("\nCurrent positions of planets in the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle * (M_PI / 180));
        float y = planets[i].distance * sin(planets[i].angle * (M_PI / 180));
        printf("Planet: %-10s | Distance: %6.2f million km | Position: (%.2f, %.2f)\n",
               planets[i].name, planets[i].distance, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    printf("Welcome to the Solar System Simulation!\n");
    printf("Press Ctrl+C to exit at any time.\n\n");

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        display_solar_system(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i]);
        }
        sleep(1); // Sleep for 1 second between steps
    }

    printf("Simulation completed.\n");
    return 0;
}