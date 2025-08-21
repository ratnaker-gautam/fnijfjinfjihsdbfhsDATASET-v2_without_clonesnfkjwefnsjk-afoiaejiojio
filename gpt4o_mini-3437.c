//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 8
#define TIME_STEP 1

typedef struct {
    char name[20];
    float distance_from_sun; // in million km
    float orbit_speed;       // in km/s
    float angle;             // Current angle in degrees
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].orbit_speed = 47.87;
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].orbit_speed = 35.02;
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].orbit_speed = 29.78;
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].orbit_speed = 24.077;
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.3;
    planets[4].orbit_speed = 13.07;
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1427;
    planets[5].orbit_speed = 9.69;
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].orbit_speed = 6.81;
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497.1;
    planets[7].orbit_speed = 5.43;
    planets[7].angle = 0;
}

void update_positions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbit_speed * TIME_STEP * 3600) / planets[i].distance_from_sun * (180 / M_PI);
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }
    }
}

void display_solar_system(Planet planets[], int step) {
    printf("Time Step: %d\n", step);
    printf("============================================\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Distance from Sun: %.2f million km, Angle: %.2f degrees\n", 
            planets[i].name, 
            planets[i].distance_from_sun, 
            planets[i].angle);
    }
    printf("============================================\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    int steps = 10; // Number of time steps to simulate

    for (int step = 0; step < steps; step++) {
        display_solar_system(planets, step);
        update_positions(planets);
        sleep(1); // Sleep to make the simulation visible with a 1 second interval
    }

    return 0;
}