//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8
#define STEPS 360

typedef struct {
    const char *name;
    double distance; // Distance from the sun in arbitrary units
    double angle;    // Current angle in radians
    double speed;    // Speed of orbit in radians per step
} Planet;

void initialize_planets(Planet *planets) {
    planets[0] = (Planet){"Mercury", 0.39, 0.0, 2 * PI / 88};   // 88 days to orbit
    planets[1] = (Planet){"Venus", 0.72, 0.0, 2 * PI / 225};     // 225 days to orbit
    planets[2] = (Planet){"Earth", 1.0, 0.0, 2 * PI / 365};      // 365 days to orbit
    planets[3] = (Planet){"Mars", 1.52, 0.0, 2 * PI / 687};      // 687 days to orbit
    planets[4] = (Planet){"Jupiter", 5.2, 0.0, 2 * PI / 4333};   // 4333 days to orbit
    planets[5] = (Planet){"Saturn", 9.58, 0.0, 2 * PI / 10759};  // 10759 days to orbit
    planets[6] = (Planet){"Uranus", 19.22, 0.0, 2 * PI / 30687}; // 30687 days to orbit
    planets[7] = (Planet){"Neptune", 30.05, 0.0, 2 * PI / 60200}; // 60200 days to orbit
}

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle > 2 * PI) {
            planets[i].angle -= 2 * PI; // Keep angle within 0 to 2*pi
        }
    }
}

void display_solar_system(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: Position (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet *planets = malloc(NUM_PLANETS * sizeof(Planet));
    if (!planets) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    initialize_planets(planets);

    for (int step = 0; step < STEPS; step++) {
        printf("Step %d:\n", step + 1);
        display_solar_system(planets);
        update_positions(planets);
        usleep(500000); // Sleep for 0.5 seconds to simulate time passing
    }

    free(planets);
    return 0;
}