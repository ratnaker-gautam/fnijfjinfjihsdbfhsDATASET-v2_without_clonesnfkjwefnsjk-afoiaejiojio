//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_POSITION 20

typedef struct {
    char name[20];
    double distance_from_sun; // in arbitrary units
    double speed; // in degrees per time unit
    double angle; // current angle in orbit
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with their distances from the sun and rotation speed
    const char *names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    const double distances[NUM_PLANETS] = {0.39, 0.72, 1.00, 1.52, 5.20, 9.58, 19.22, 30.05}; // AU
    const double speeds[NUM_PLANETS] = {4.74, 3.50, 2.99, 2.41, 1.31, 0.97, 0.68, 0.54}; // degrees/day

    for (int i = 0; i < NUM_PLANETS; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].distance_from_sun = distances[i];
        planets[i].speed = speeds[i];
        planets[i].angle = 0.0; // Start at 0 degrees
    }
}

void update_orbit(Planet *planet) {
    planet->angle += planet->speed; // Increase angle based on speed
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0; // Wrap around angle
    }
}

void draw_solar_system(Planet planets[]) {
    printf("\nCurrent Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        int position = (int)(planets[i].distance_from_sun * MAX_POSITION / NUM_PLANETS);
        printf("%s: ", planets[i].name);
        for (int j = 0; j < position; j++) {
            printf(" ");
        }
        printf("o (Angle: %.2f degrees)\n", planets[i].angle);
    }
    printf("\n");
}

void simulate_solar_system() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        draw_solar_system(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i]);
        }
        sleep(1); // Pause for a second before the next update
    }
}

int main() {
    simulate_solar_system();
    return 0;
}