//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 1000
#define TIME_DELAY 100000 // in microseconds

typedef struct {
    char name[20];
    double distance_from_sun; // in millions of km
    double speed;              // in km/s
    double angle;              // current angle in degrees
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planet data
    strcpy(planets[0].name, "Mercury");
    planets[0].distance_from_sun = 57.91;
    planets[0].speed = 47.87;

    strcpy(planets[1].name, "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].speed = 35.02;

    strcpy(planets[2].name, "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].speed = 29.78;

    strcpy(planets[3].name, "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].speed = 24.07;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance_from_sun = 778.5;
    planets[4].speed = 13.07;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance_from_sun = 1427;
    planets[5].speed = 9.69;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].speed = 6.81;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance_from_sun = 4497;
    planets[7].speed = 5.43;
}

void update_positions(Planet planets[]) {
    // Update the position of each planet based on its speed
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed / planets[i].distance_from_sun) * 360.0;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // reset angle to ensure it remains within bounds
        }
    }
}

void display_positions(const Planet planets[]) {
    printf("\nCurrent Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance_from_sun * cos(planets[i].angle * (M_PI / 180));
        double y = planets[i].distance_from_sun * sin(planets[i].angle * (M_PI / 180));
        printf("%s: Position (X: %.2f, Y: %.2f)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        update_positions(planets);
        display_positions(planets);
        usleep(TIME_DELAY); // Pause to simulate time passing (in microseconds)
    }
    
    return 0;
}