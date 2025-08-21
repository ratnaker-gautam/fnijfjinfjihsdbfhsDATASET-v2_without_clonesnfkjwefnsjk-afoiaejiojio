//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define PI 3.14159265
#define NUM_PLANETS 8

typedef struct {
    char name[20];
    float distance_from_sun; // in million km
    float orbital_period; // in Earth days
    float radius; // in km
    float mass; // in kg
} Planet;

void initialize_planets(Planet planets[]);
void display_solar_system(Planet planets[]);
void calculate_orbit(Planet planets[], int day_count);

int main() {
    Planet planets[NUM_PLANETS];
    int day_count = 0;

    initialize_planets(planets);

    while (day_count < 365) {
        printf("\nDay %d:\n", day_count);
        display_solar_system(planets);
        calculate_orbit(planets, day_count);
        sleep(1); // simulating the passage of time
        day_count++;
    }

    return 0;
}

void initialize_planets(Planet planets[]) {
    // Planet data: name, distance from sun (million km), orbital period (days), radius (km), mass (kg)
    char names[NUM_PLANETS][20] = {"Mercury", "Venus", "Earth", "Mars",
                                    "Jupiter", "Saturn", "Uranus", "Neptune"};
    float distances[NUM_PLANETS] = {0.39, 0.72, 1.00, 1.52, 
                                      5.20, 9.58, 19.22, 30.07};
    float periods[NUM_PLANETS] = {88, 225, 365, 687, 
                                   4333, 10759, 30687, 59800};
    float radii[NUM_PLANETS] = {2439.7, 6051.8, 6371, 3389.5, 
                                 69911, 58232, 25362, 24622};
    float masses[NUM_PLANETS] = {3.30e23, 4.87e24, 5.97e24, 6.42e23, 
                                  1.90e27, 5.68e26, 8.68e25, 1.02e26};

    for (int i = 0; i < NUM_PLANETS; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].distance_from_sun = distances[i];
        planets[i].orbital_period = periods[i];
        planets[i].radius = radii[i];
        planets[i].mass = masses[i];
    }
}

void display_solar_system(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("  Distance from Sun: %.2f million km\n", planets[i].distance_from_sun);
        printf("  Orbital Period: %.2f days\n", planets[i].orbital_period);
        printf("  Radius: %.2f km\n", planets[i].radius);
        printf("  Mass: %.2e kg\n\n", planets[i].mass);
    }
}

void calculate_orbit(Planet planets[], int day_count) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        float angle = (360.0 / planets[i].orbital_period) * day_count; // degrees
        printf("%s is at angle %.2f degrees on day %d.\n", planets[i].name, angle, day_count);
    }
}