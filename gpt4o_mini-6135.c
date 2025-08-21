//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 1.0
#define SECONDS_PER_DAY 86400.0 // One day in seconds
#define SCALE 0.1 // Scale to reduce the size of the system

typedef struct {
    char name[20];
    double distance; // Distance from the sun in millions of km
    double radius;   // Radius in thousands of km
    double orbit_period; // Orbit period in Earth days
    double angle;    // Current angle in degrees
} Planet;

void initialize_system(Planet *planets) {
    // Initialize the planets with distance from the sun, radius, and orbital periods
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91; // in millions of km
    planets[0].radius = 2.44;     // in thousands of km
    planets[0].orbit_period = 88.0; // in days
    planets[0].angle = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].radius = 6.05;
    planets[1].orbit_period = 225.0;
    planets[1].angle = 0.0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].radius = 6.37;
    planets[2].orbit_period = 365.0;
    planets[2].angle = 0.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].radius = 3.39;
    planets[3].orbit_period = 687.0;
    planets[3].angle = 0.0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.5;
    planets[4].radius = 69.911;
    planets[4].orbit_period = 4331.0;
    planets[4].angle = 0.0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1433.5;
    planets[5].radius = 58.232;
    planets[5].orbit_period = 10747.0;
    planets[5].angle = 0.0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2872.5;
    planets[6].radius = 25.362;
    planets[6].orbit_period = 30589.0;
    planets[6].angle = 0.0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4495.1;
    planets[7].radius = 24.622;
    planets[7].orbit_period = 59800.0;
    planets[7].angle = 0.0;
}

void update_positions(Planet *planets, double time_elapsed) {
    // Update the angle of each planet based on their orbit period
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (time_elapsed / planets[i].orbit_period) * 360.0; // in degrees
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep the angle within 0-360
        }
    }
}

void draw_solar_system(Planet *planets) {
    printf("\033[H\033[J"); // Clear console
    printf("Solar System Simulation\n");
    printf("Sun (Radius: %.2f km)\n", SUN_RADIUS);

    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * SCALE * cos(planets[i].angle * M_PI / 180.0);
        double y = planets[i].distance * SCALE * sin(planets[i].angle * M_PI / 180.0);
        printf("%s: Position (%.2f, %.2f) km, Radius: %.2f km\n",
               planets[i].name,
               x,
               y,
               planets[i].radius);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_system(planets);

    double elapsed_time = 0.0;
    while (1) {
        update_positions(planets, elapsed_time);
        draw_solar_system(planets);
        elapsed_time += SECONDS_PER_DAY; // Increment the time by one day
        usleep(500000); // Sleep for half a second
    }

    return 0;
}