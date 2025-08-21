//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8
#define SCALE 0.1 // scale for display

typedef struct {
    char name[20];
    double distance; // distance from the sun in million km
    double size; // size (radius) in km
    double angle; // current angle in degrees
    double speed; // angular speed in degrees per year
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with their respective attributes
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 2439.7;
    planets[0].angle = 0.0;
    planets[0].speed = 47.87;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].size = 6051.8;
    planets[1].angle = 0.0;
    planets[1].speed = 35.02;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 6371.0;
    planets[2].angle = 0.0;
    planets[2].speed = 29.78;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].size = 3389.5;
    planets[3].angle = 0.0;
    planets[3].speed = 24.07;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.5;
    planets[4].size = 69911.0;
    planets[4].angle = 0.0;
    planets[4].speed = 13.07;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1434.0;
    planets[5].size = 58232.0;
    planets[5].angle = 0.0;
    planets[5].speed = 9.69;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2871.0;
    planets[6].size = 25362.0;
    planets[6].angle = 0.0;
    planets[6].speed = 6.81;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4497.1;
    planets[7].size = 24622.0;
    planets[7].angle = 0.0;
    planets[7].speed = 5.43;
}

void updatePlanetPositions(Planet planets[], double years) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * years;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\n-----------------------------------\n");
    printf("Solar System Simulation\n");
    printf("-----------------------------------\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * PI / 180.0) * SCALE;
        double y = planets[i].distance * sin(planets[i].angle * PI / 180.0) * SCALE;

        printf("%s (Distance: %.2f million km, Size: %.2f km) ", planets[i].name, 
               planets[i].distance, planets[i].size);
        printf("Position: (%.2f, %.2f)\n", x, y);
    }

    printf("-----------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    double yearsPassed = 0.0;
    
    while (1) {
        displaySolarSystem(planets);
        updatePlanetPositions(planets, 1.0);  // Update for one year
        sleep(1); // Pause for a second
        yearsPassed += 1.0;
    }
    
    return 0;
}