//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 10
#define SCALE 5

typedef struct {
    char name[20];
    float distance_from_sun; // in arbitrary units
    float orbital_speed; // in arbitrary units
    float angle; // current angle in radians
} Planet;

void initialize_planets(Planet planets[]) {
    // Initializing planets with name, distance from sun, and orbital speed
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 0.39 * SCALE;
    planets[0].orbital_speed = 4.74;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 0.72 * SCALE;
    planets[1].orbital_speed = 3.50;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 1.00 * SCALE;
    planets[2].orbital_speed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 1.52 * SCALE;
    planets[3].orbital_speed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 5.20 * SCALE;
    planets[4].orbital_speed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 9.58 * SCALE;
    planets[5].orbital_speed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 19.22 * SCALE;
    planets[6].orbital_speed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 30.05 * SCALE;
    planets[7].orbital_speed = 0.54;
}

void update_planet_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbital_speed * (M_PI / 180.0); // Updating angle in radians
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Wrap angle
        }
    }
}

void draw_solar_system(const Planet planets[]) {
    system("clear"); // Clear the console

    // Drawing the sun
    for (int i = 0; i < SUN_RADIUS; i++) {
        printf(" ");
    }
    printf("☼\n");

    // Drawing each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].distance_from_sun * cos(planets[i].angle));
        int y = (int)(planets[i].distance_from_sun * sin(planets[i].angle));

        // Centering the planets relative to the sun position
        for (int j = 0; j < (int)(SUN_RADIUS - x); j++) {
            printf(" ");
        }
        printf("%s", planets[i].name);
        
        for (int j = 0; j < (int)(abs(y) * SCALE); j++) {
            printf(" ");
        }
        
        printf("●\n");
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    while (1) {
        draw_solar_system(planets);
        update_planet_positions(planets);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}