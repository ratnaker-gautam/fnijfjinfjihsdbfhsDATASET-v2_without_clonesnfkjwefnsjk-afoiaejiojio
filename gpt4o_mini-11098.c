//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: high level of detail
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS          2
#define PLANET_COUNT        8
#define SIMULATION_DURATION 20 // in seconds
#define TIME_STEP           0.1 // seconds

typedef struct {
    const char *name;
    double distance; // in arbitrary units
    double speed;    // in arbitrary units per second
    double angle;    // current angle in radians
} Planet;

// Initialize the planets
void init_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 3.0, 4.74, 0.0};
    planets[1] = (Planet){"Venus", 5.0, 3.5, 0.0};
    planets[2] = (Planet){"Earth", 6.0, 2.98, 0.0};
    planets[3] = (Planet){"Mars", 8.0, 2.41, 0.0};
    planets[4] = (Planet){"Jupiter", 12.0, 1.31, 0.0};
    planets[5] = (Planet){"Saturn", 15.0, 0.97, 0.0};
    planets[6] = (Planet){"Uranus", 18.0, 0.68, 0.0};
    planets[7] = (Planet){"Neptune", 22.0, 0.54, 0.0};
}

void update_planet_positions(Planet planets[]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].angle += planets[i].speed * TIME_STEP / planets[i].distance; // update angle
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // wrap around
        }
    }
}

void draw_solar_system(Planet planets[]) {
    printf("\033[H\033[J"); // Clear screen

    // Draw the Sun
    printf("    ");
    for (int i = 0; i < SUN_RADIUS; i++) {
        printf(" ");
    }
    printf("☀️\n\n");

    // Draw the orbits and planets
    for (int i = 0; i < PLANET_COUNT; i++) {
        int distance = (int)(planets[i].distance);
        int x = (int)(distance * cos(planets[i].angle));
        int y = (int)(distance * sin(planets[i].angle));

        // Print empty lines to match the distance
        for (int j = 0; j < distance + 1; j++) printf("\n");
        printf("%*s(%s)\n", x + SUN_RADIUS + 1, "", planets[i].name);
    }

    printf("\n");
}

int main() {
    Planet planets[PLANET_COUNT];
    init_planets(planets);

    double elapsed_time = 0.0;

    while (elapsed_time < SIMULATION_DURATION) {
        draw_solar_system(planets);
        
        update_planet_positions(planets);
        sleep(1); // Pause for a second to simulate time passing
        elapsed_time += TIME_STEP;
    }

    printf("Simulation Ended.\n");
    return 0;
}