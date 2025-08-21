//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 3600 // total steps for simulating one full orbit
#define ORBIT_RADIUS_SCALE 6 // scale to visually enhance the orbital path

typedef struct {
    char name[20];
    double distance_from_sun; // in AU (Astronomical Units)
    double orbital_period; // in Earth years
    double angle; // current angle in orbit (in degrees)
} Planet;

void initialize_planets(Planet planets[NUM_PLANETS]) {
    // Initialize planets with names, distances in AU, and orbital periods in Earth years
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 0.39;
    planets[0].orbital_period = 0.241;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 0.72;
    planets[1].orbital_period = 0.615;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 1.00;
    planets[2].orbital_period = 1.00;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 1.52;
    planets[3].orbital_period = 1.88;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 5.20;
    planets[4].orbital_period = 11.86;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 9.58;
    planets[5].orbital_period = 29.46;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 19.22;
    planets[6].orbital_period = 84.01;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 30.05;
    planets[7].orbital_period = 164.8;
}

void print_solar_system(Planet planets[NUM_PLANETS], int step) {
    system("clear"); // clear console for next frame

    printf("Solar System Simulation Step: %d\n", step);
    printf("=======================================\n");

    // Calculate and display planet positions
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (360.0 / (SIMULATION_STEPS / planets[i].orbital_period));
        if (planets[i].angle >= 360.0) planets[i].angle -= 360.0;

        double x = planets[i].distance_from_sun * cos(planets[i].angle * (M_PI / 180.0));
        double y = planets[i].distance_from_sun * sin(planets[i].angle * (M_PI / 180.0));

        printf("%s: [ X: %.2f, Y: %.2f ]\n", planets[i].name, x * ORBIT_RADIUS_SCALE, y * ORBIT_RADIUS_SCALE);
    }

    usleep(100000); // sleep for a short duration to simulate time passing
}

int main() {
    Planet planets[NUM_PLANETS];

    initialize_planets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        print_solar_system(planets, step);
    }

    printf("Simulation completed!\n");

    return 0;
}