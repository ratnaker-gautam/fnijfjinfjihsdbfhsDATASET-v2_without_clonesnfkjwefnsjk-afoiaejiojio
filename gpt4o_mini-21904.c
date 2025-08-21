//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 50000 // Time step for simulation (in microseconds)

typedef struct {
    char name[20];
    double distance; // average distance from sun in millions of km
    double size;     // radius in km
    double orbitSpeed; // speed of orbit in km/s
    double angle;    // current angle in degrees
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 57.91, 2439.7, 47.87, 0.0},
    {"Venus", 108.21, 6051.8, 35.02, 0.0},
    {"Earth", 149.60, 6371.0, 29.78, 0.0},
    {"Mars", 227.92, 3389.5, 24.07, 0.0},
    {"Jupiter", 778.57, 69911.0, 13.07, 0.0},
    {"Saturn", 1439.0, 58232.0, 9.69, 0.0},
    {"Uranus", 2871.0, 25362.0, 6.81, 0.0},
    {"Neptune", 4497.1, 24622.0, 5.43, 0.0},
};

void calculate_orbit(Planet *planet) {
    // Calculate new angle based on speed and elapsed time
    planet->angle += (planet->orbitSpeed * (TIME_STEP / 1e6)) / planet->distance;
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

void display_solar_system() {
    printf("Solar System Simulation\n");
    printf("========================\n");
    printf("Name        Distance (M km)   Size (km)   Angle (degrees)\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s   %-15.2f   %-10.1f   %-15.2f\n", planets[i].name, planets[i].distance, planets[i].size, planets[i].angle);
    }
    printf("---------------------------------------------------------\n");
}

int main() {
    // Set up the simulations
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Initializing %s...\n", planets[i].name);
    }
    
    // Simulation loop
    while (1) {
        display_solar_system();
        for (int i = 0; i < NUM_PLANETS; i++) {
            calculate_orbit(&planets[i]);
        }
        usleep(TIME_STEP); // Sleep for the defined time step
        printf("\033[H\033[J"); // Clear the console (ANSI escape sequence)
    }

    return 0;
}