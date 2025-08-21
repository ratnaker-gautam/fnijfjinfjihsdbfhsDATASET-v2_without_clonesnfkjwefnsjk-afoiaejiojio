//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1
#define GRAVITY_CONSTANT 6.67430e-11

typedef struct {
    char name[16];
    double mass; // in kg
    double distance; // distance from sun in meters
    double velocity; // in m/s
    double angle; // angle in radians
} Planet;

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the angle based on velocity
        planets[i].angle += planets[i].velocity * TIME_STEP;
        // Wrap the angle
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
        // Calculate new position
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);

        printf("%s Position: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

void initialize_planets(Planet *planets) {
    // Initialize planets with arbitrary values
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 57.91e9;
    planets[0].velocity = 47.87e3; // m/s
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 108.2e9;
    planets[1].velocity = 35.02e3;
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 149.6e9;
    planets[2].velocity = 29.78e3;
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.39e23;
    planets[3].distance = 227.9e9;
    planets[3].velocity = 24.07e3;
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 778.5e9;
    planets[4].velocity = 13.07e3;
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 1433.5e9;
    planets[5].velocity = 9.69e3;
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 2872.5e9;
    planets[6].velocity = 6.81e3;
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 4495.1e9;
    planets[7].velocity = 5.43e3;
    planets[7].angle = 0;
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int i = 0; i < 100; i++) { // Run for 100 time steps
        printf("\nTime Step %d:\n", i);

        update_positions(planets);
        
        printf("\nSleeping for 0.5 seconds...\n");
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}