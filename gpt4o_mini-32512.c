//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 8
#define ORBIT_CYCLES 20 // Number of cycles to simulate
#define SUN_SYMBOL "☼"
#define SKY_SYMBOL "."

typedef struct Planet {
    char name[20];
    double distance_from_sun;
    double speed; // Speed of orbit
    double angle; // Current angle in orbit
} Planet;

void initialize_planets(Planet planets[NUM_PLANETS]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 3.0; // distance units
    planets[0].speed = 0.2; // arbitrary units
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 4.0;
    planets[1].speed = 0.15;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 5.0;
    planets[2].speed = 0.1;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 6.0;
    planets[3].speed = 0.075;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 8.0;
    planets[4].speed = 0.05;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 10.0;
    planets[5].speed = 0.025;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 12.0;
    planets[6].speed = 0.015;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 14.0;
    planets[7].speed = 0.01;
    planets[7].angle = 0.0;
}

void update_planet_positions(Planet planets[NUM_PLANETS]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep the angle between 0 and 360
        }
    }
}

void display_solar_system(Planet planets[NUM_PLANETS]) {
    system("clear"); // Clears the screen (Linux)
    printf("Simulation of the Solar System\n");
    printf("%s\n", SUN_SYMBOL);
    for (int i = 0; i < NUM_PLANETS; i++) {
        int position_x = (int)(planets[i].distance_from_sun * cos(planets[i].angle * M_PI / 180));
        int position_y = (int)(planets[i].distance_from_sun * sin(planets[i].angle * M_PI / 180));

        printf("    %s is at (%2d, %2d)\n", planets[i].name, position_x, position_y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int cycle = 0; cycle < ORBIT_CYCLES; cycle++) {
        display_solar_system(planets);
        update_planet_positions(planets);
        usleep(500000); // Sleep for half a second to slow down the simulation
    }

    return 0;
}