//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 360
#define PI 3.141592653589793
#define SUN_RADIUS 5

typedef struct {
    char *name;
    double distance_from_sun;
    double radius;
    double angular_position; // in radians
    double speed;            // angular speed in radians per step
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39 * SUN_RADIUS, 0.02, 0.0, 0.1};
    planets[1] = (Planet){"Venus", 0.72 * SUN_RADIUS, 0.05, 0.0, 0.07};
    planets[2] = (Planet){"Earth", 1.0 * SUN_RADIUS, 0.05, 0.0, 0.05};
    planets[3] = (Planet){"Mars", 1.52 * SUN_RADIUS, 0.04, 0.0, 0.03};
    planets[4] = (Planet){"Jupiter", 5.2 * SUN_RADIUS, 0.1, 0.0, 0.02};
    planets[5] = (Planet){"Saturn", 9.58 * SUN_RADIUS, 0.08, 0.0, 0.017};
    planets[6] = (Planet){"Uranus", 19.22 * SUN_RADIUS, 0.06, 0.0, 0.01};
    planets[7] = (Planet){"Neptune", 30.05 * SUN_RADIUS, 0.05, 0.0, 0.008};
}

void update_planet_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].angular_position += planets[i].speed;
        if (planets[i].angular_position >= 2 * PI) {
            planets[i].angular_position -= 2 * PI;
        }
    }
}

void draw_solar_system(Planet planets[]) {
    printf("\033[2J"); // Clear the screen
    printf("\033[1;1H"); // Move cursor to top left
    printf("Solar System Simulation\n");
    
    // Draw the Sun
    printf("\n");
    for (int i = 0; i < SUN_RADIUS * 2; i++) {
        for (int j = 0; j < SUN_RADIUS * 2; j++) {
            if (sqrt(pow(i - SUN_RADIUS, 2) + pow(j - SUN_RADIUS, 2)) < SUN_RADIUS) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Draw each planet's position
    for (int i = 0; i < NUM_PLANETS; ++i) {
        int x = (int)(planets[i].distance_from_sun * cos(planets[i].angular_position));
        int y = (int)(planets[i].distance_from_sun * sin(planets[i].angular_position));

        printf("Planet %s is at (%d, %d)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int step = 0; step < SIMULATION_STEPS; ++step) {
        update_planet_positions(planets);
        draw_solar_system(planets);
        usleep(100000); // Sleep for a brief moment to control the speed of simulation
    }

    return 0;
}