//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIMESTEP 1000 // Time step in milliseconds
#define G 6.67430e-11 // Gravitational constant
#define AU 1.496e11   // 1 Astronomical Unit in meters

typedef struct {
    char name[20];
    double mass;        // in kg
    double radius;      // in meters
    double distance;    // distance from the sun, in meters
    double speed;       // speed in m/s
    double angle;       // position in radians
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    // Initializing planets with arbitrary values for demonstration
    sprintf(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].radius = 2.4397e6;
    planets[0].distance = 0.387 * AU;
    planets[0].speed = 47.87 * 1000;

    sprintf(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].radius = 6.0518e6;
    planets[1].distance = 0.723 * AU;
    planets[1].speed = 35.02 * 1000;

    sprintf(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].radius = 6.371e6;
    planets[2].distance = 1 * AU;
    planets[2].speed = 29.78 * 1000;

    sprintf(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].radius = 3.3895e6;
    planets[3].distance = 1.524 * AU;
    planets[3].speed = 24.07 * 1000;

    sprintf(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].radius = 6.9911e7;
    planets[4].distance = 5.204 * AU;
    planets[4].speed = 13.07 * 1000;

    sprintf(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].radius = 5.8232e7;
    planets[5].distance = 9.582 * AU;
    planets[5].speed = 9.69 * 1000;

    sprintf(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].radius = 2.5362e7;
    planets[6].distance = 19.191 * AU;
    planets[6].speed = 6.81 * 1000;

    sprintf(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].radius = 2.4622e7;
    planets[7].distance = 30.071 * AU;
    planets[7].speed = 5.43 * 1000;
}

void updatePlanetPositions() {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        planets[i].angle += (planets[i].speed / planets[i].distance) * TIMESTEP / 1000.0; // Update angle
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Keep angle in [0, 2PI)
        }
    }
}

void displayPlanets() {
    system("clear");
    printf("Simulation of the Solar System\n");
    printf("====================================\n");
    for (int i = 0; i < NUM_PLANETS; ++i) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s:\n", planets[i].name);
        printf("  Position: ( %.2f, %.2f )\n", x, y);
    }
    printf("====================================\n");
}

int main() {
    initializePlanets();
    while (1) {
        updatePlanetPositions();
        displayPlanets();
        usleep(TIMESTEP * 1000); // Sleep for the timestep duration
    }
    return 0;
}