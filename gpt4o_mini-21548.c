//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265359

typedef struct {
    char name[20];
    float distance; // in million km
    float size;     // in kilometers
    float orbit;    // in days
    float angle;    // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 2439.7;
    planets[0].orbit = 88;
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21;
    planets[1].size = 6051.8;
    planets[1].orbit = 225;
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 6371.0;
    planets[2].orbit = 365;
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.92;
    planets[3].size = 3389.5;
    planets[3].orbit = 687;
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57;
    planets[4].size = 69911.0;
    planets[4].orbit = 4333;
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1427.0;
    planets[5].size = 58232.0;
    planets[5].orbit = 10759;
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2871.0;
    planets[6].size = 25362.0;
    planets[6].orbit = 30687;
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4497.1;
    planets[7].size = 24622.0;
    planets[7].orbit = 60190;
    planets[7].angle = 0;
}

void calculateOrbit(Planet *planet, float time_passed) {
    planet->angle += (360.0 / planet->orbit) * (time_passed / 24);
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

void displaySystem(Planet planets[]) {
    printf("\nCurrent positions of the planets around the Sun:\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        float radians = (planets[i].angle * PI) / 180.0;
        float x = planets[i].distance * cos(radians);
        float y = planets[i].distance * sin(radians);

        printf("Planet: %-10s | Distance: %4.2f million km | Position: (%.2f, %.2f)\n", 
                planets[i].name, planets[i].distance, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    int days = 0;
    float time_increment = 1.0; 

    initializePlanets(planets);

    while (1) {
        printf("Day %d:\n", days);
        displaySystem(planets);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            calculateOrbit(&planets[i], time_increment);
        }
        
        days++;
        usleep(1000000); // Sleep for one second
    }

    return 0;
}