//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    float distance; // distance from sun in millions of km
    float radius;   // radius in km
    float orbitalPeriod; // in Earth days
    float angle;    // Current angle in orbit
} Planet;

Planet createPlanet(const char *name, float distance, float radius, float orbitalPeriod) {
    Planet p;
    snprintf(p.name, sizeof(p.name), "%s", name);
    p.distance = distance;
    p.radius = radius;
    p.orbitalPeriod = orbitalPeriod;
    p.angle = 0; // Start angle at 0
    return p;
}

void updatePlanets(Planet planets[], float timeIncrement) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (360.0 / planets[i].orbitalPeriod) * timeIncrement; // Update angle based on orbital period
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle if it goes full circle
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    system("clear"); // Clear the console

    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle * PI / 180);
        float y = planets[i].distance * sin(planets[i].angle * PI / 180);
        printf("%s: Position (%.2f, %.2f) - Radius: %.1f km\n", planets[i].name, x, y, planets[i].radius);
    }
}

int main() {
    Planet planets[NUM_PLANETS];

    // Define the planets in the solar system
    planets[0] = createPlanet("Mercury", 57.91, 2439.7, 88);
    planets[1] = createPlanet("Venus", 108.2, 6051.8, 225);
    planets[2] = createPlanet("Earth", 149.6, 6371.0, 365);
    planets[3] = createPlanet("Mars", 227.9, 3389.5, 687);
    planets[4] = createPlanet("Jupiter", 778.5, 69911.0, 4331);
    planets[5] = createPlanet("Saturn", 1433.5, 58232.0, 10747);
    planets[6] = createPlanet("Uranus", 2872.5, 25362.0, 30589);
    planets[7] = createPlanet("Neptune", 4495.1, 24622.0, 59800);

    float simulationTime = 0.1; // Each iteration represents a fraction of a day

    while (1) {
        updatePlanets(planets, simulationTime);
        drawSolarSystem(planets);
        usleep(200000); // Sleep for 200 milliseconds to simulate time passing
    }

    return 0;
}