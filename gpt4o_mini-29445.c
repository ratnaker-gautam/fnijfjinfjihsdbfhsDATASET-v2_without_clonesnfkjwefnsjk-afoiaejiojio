//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: minimalist
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define PI 3.14159
#define NUM_PLANETS 8
#define SCALE 0.1

typedef struct {
    char name[20];
    double distance;  // Distance from the sun in arbitrary units
    double speed;     // Orbital speed in rad/s
    double angle;     // Current angle in radians
} Planet;

void initialize_planets(Planet planets[]) {
    const char *names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars",
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    const double distances[NUM_PLANETS] = {
        0.39, 0.72, 1.0, 1.52,
        5.2, 9.58, 19.22, 30.07
    };
    const double speeds[NUM_PLANETS] = {
        4.74, 3.50, 2.98, 2.41,
        1.31, 0.97, 0.68, 0.54
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distance = distances[i];
        planets[i].speed = speeds[i];
        planets[i].angle = 0.0;
    }
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle > 2 * PI) {
            planets[i].angle -= 2 * PI;
        }
    }
}

void draw_solar_system(const Planet planets[]) {
    printf("\033[H\033[J"); // Clear the console

    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * SCALE * cos(planets[i].angle);
        double y = planets[i].distance * SCALE * sin(planets[i].angle);

        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    fflush(stdout);
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        draw_solar_system(planets);
        update_planets(planets);
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}