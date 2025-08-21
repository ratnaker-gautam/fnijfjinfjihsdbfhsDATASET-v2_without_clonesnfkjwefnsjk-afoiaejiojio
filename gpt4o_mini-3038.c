//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in km
    double distance_from_sun; // in million km
    double orbital_period; // in Earth years
    double x, y, z; // position in space
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize planets with names, mass, radius, distance from the sun, and orbital period
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].radius = 2439.7;
    planets[0].distance_from_sun = 57.91;
    planets[0].orbital_period = 0.240846;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].radius = 6051.8;
    planets[1].distance_from_sun = 108.2;
    planets[1].orbital_period = 0.615197;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].radius = 6371.0;
    planets[2].distance_from_sun = 149.6;
    planets[2].orbital_period = 1.000000;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.420e23;
    planets[3].radius = 3389.5;
    planets[3].distance_from_sun = 227.9;
    planets[3].orbital_period = 1.880845;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].radius = 69911.0;
    planets[4].distance_from_sun = 778.5;
    planets[4].orbital_period = 11.862;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].radius = 58232.0;
    planets[5].distance_from_sun = 1433.5;
    planets[5].orbital_period = 29.457;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].radius = 25362.0;
    planets[6].distance_from_sun = 2872.5;
    planets[6].orbital_period = 84.020;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].radius = 24622.0;
    planets[7].distance_from_sun = 4495.1;
    planets[7].orbital_period = 164.8;
}

void update_positions(Planet *planets, double time_years) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double angle = 2 * M_PI * (time_years / planets[i].orbital_period);
        planets[i].x = planets[i].distance_from_sun * cos(angle);
        planets[i].y = planets[i].distance_from_sun * sin(angle);
        planets[i].z = 0; // For simplicity, we ignore the z-axis
    }
}

void print_solar_system(Planet *planets, double time_years) {
    printf("Year: %f\n", time_years);
    printf("Solar System Positions:\n");
    printf("------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-15s %-10s\n", "Name", "Mass(kg)", "Radius(km)", "Distance(Mkm)", "Coordinates");
    printf("------------------------------------------------\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s %-10.2e %-10.2f %-15.2f (%.2f, %.2f, %.2f)\n",
               planets[i].name,
               planets[i].mass,
               planets[i].radius,
               planets[i].distance_from_sun,
               planets[i].x,
               planets[i].y,
               planets[i].z);
    }
    printf("------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    double simulation_time = 0.0;
    double time_increment = 0.5; // Run simulation in half-year steps
    int simulation_steps = 200; // Total simulation steps

    for (int step = 0; step < simulation_steps; step++) {
        print_solar_system(planets, simulation_time);
        update_positions(planets, simulation_time);
        simulation_time += time_increment;

        // Sleep for dramatic effect
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    return 0;
}