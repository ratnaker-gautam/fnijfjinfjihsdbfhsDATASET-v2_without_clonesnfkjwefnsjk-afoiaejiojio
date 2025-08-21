//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIMULATION_DAYS 365

typedef struct {
    char name[20];
    double distance_from_sun; // in million km
    double orbital_speed; // in km/s
    double angle; // current angle in degrees
} Planet;

void initialize_planets(Planet planets[]) {
    // Initializing planets' attributes: {name, distance_from_sun, orbital_speed}
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91; // million km
    planets[0].orbital_speed = 47.87; // km/s
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.21; // million km
    planets[1].orbital_speed = 35.02; // km/s
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6; // million km
    planets[2].orbital_speed = 29.78; // km/s
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.92; // million km
    planets[3].orbital_speed = 24.07; // km/s
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.57; // million km
    planets[4].orbital_speed = 13.07; // km/s
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1433.5; // million km
    planets[5].orbital_speed = 9.69; // km/s
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2872.5; // million km
    planets[6].orbital_speed = 6.81; // km/s
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4495.1; // million km
    planets[7].orbital_speed = 5.43; // km/s
    planets[7].angle = 0.0;
}

void simulate_orbit(Planet *planet) {
    // Update the planet's angle based on its orbital speed
    planet->angle += (planet->orbital_speed * (1.0 / 86400.0)) * (360.0 / (2 * M_PI * planet->distance_from_sun * 1e6 / 299792458.0));
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

void print_planet_positions(Planet planets[]) {
    printf("\nCurrent positions of the planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Angle: %.2f degrees\n", planets[i].name, planets[i].angle);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    printf("Simulating one year of the Solar System...\n");
    for (int day = 1; day <= SIMULATION_DAYS; day++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            simulate_orbit(&planets[j]);
        }
        if (day % 30 == 0) { // Print positions every month
            printf("\nDay %d:\n", day);
            print_planet_positions(planets);
        }
    }
    printf("\nSimulation complete!\n");
    return 0;
}