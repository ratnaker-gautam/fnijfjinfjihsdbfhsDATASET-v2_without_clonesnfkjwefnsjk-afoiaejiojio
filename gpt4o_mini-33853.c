//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double radius;       // in km
    double distance;     // from the sun in km
    double speed;        // in km/s
    double angle;        // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with some values
    sprintf(planets[0].name, "Mercury");
    planets[0].radius = 2439.7;
    planets[0].distance = 57000000;
    planets[0].speed = 47.87;
    planets[0].angle = 0.0;

    sprintf(planets[1].name, "Venus");
    planets[1].radius = 6051.8;
    planets[1].distance = 108200000;
    planets[1].speed = 35.02;
    planets[1].angle = 0.0;

    sprintf(planets[2].name, "Earth");
    planets[2].radius = 6371.0;
    planets[2].distance = 149600000;
    planets[2].speed = 29.78;
    planets[2].angle = 0.0;

    sprintf(planets[3].name, "Mars");
    planets[3].radius = 3389.5;
    planets[3].distance = 227900000;
    planets[3].speed = 24.07;
    planets[3].angle = 0.0;

    sprintf(planets[4].name, "Jupiter");
    planets[4].radius = 69911.0;
    planets[4].distance = 778500000;
    planets[4].speed = 13.07;
    planets[4].angle = 0.0;

    sprintf(planets[5].name, "Saturn");
    planets[5].radius = 58232.0;
    planets[5].distance = 1427000000;
    planets[5].speed = 9.69;
    planets[5].angle = 0.0;

    sprintf(planets[6].name, "Uranus");
    planets[6].radius = 25362.0;
    planets[6].distance = 2871000000;
    planets[6].speed = 6.81;
    planets[6].angle = 0.0;
    
    sprintf(planets[7].name, "Neptune");
    planets[7].radius = 24622.0;
    planets[7].distance = 4495000000;
    planets[7].speed = 5.43;
    planets[7].angle = 0.0;
}

void updateOrbit(Planet *planet, double timeStep) {
    // Update the angle of the planet based on time
    planet->angle += (planet->speed / planet->distance) * timeStep;
    if (planet->angle >= 2 * PI) {
        planet->angle -= 2 * PI;
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\n*** Solar System Simulation ***\n");
    printf("--------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %-10s | Angle: %.2f radians | Distance from Sun: %.2f km\n",
               planets[i].name, planets[i].angle, planets[i].distance);
    }
    printf("--------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double timeStep = 1.0; // Time in seconds
    for (int t = 0; t < 100; t++) { // Simulate for 100 seconds
        displaySolarSystem(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateOrbit(&planets[i], timeStep);
        }
        sleep(1); // Sleep for 1 second
    }

    return 0;
}