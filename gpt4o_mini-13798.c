//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_STEP 0.1 // years

typedef struct {
    char name[20];
    float distance; // distance from the sun in AU
    float orbitalPeriod; // orbital period in years
    float angle; // current angle in radians
    float size; // relative size
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets
    sprintf(planets[0].name, "Mercury");
    planets[0].distance = 0.39;
    planets[0].orbitalPeriod = 0.241;
    planets[0].size = 0.055;

    sprintf(planets[1].name, "Venus");
    planets[1].distance = 0.72;
    planets[1].orbitalPeriod = 0.615;
    planets[1].size = 0.949;

    sprintf(planets[2].name, "Earth");
    planets[2].distance = 1.0;
    planets[2].orbitalPeriod = 1.0;
    planets[2].size = 1.0;

    sprintf(planets[3].name, "Mars");
    planets[3].distance = 1.52;
    planets[3].orbitalPeriod = 1.88;
    planets[3].size = 0.532;

    sprintf(planets[4].name, "Jupiter");
    planets[4].distance = 5.2;
    planets[4].orbitalPeriod = 11.86;
    planets[4].size = 11.21;

    sprintf(planets[5].name, "Saturn");
    planets[5].distance = 9.58;
    planets[5].orbitalPeriod = 29.46;
    planets[5].size = 9.45;

    sprintf(planets[6].name, "Uranus");
    planets[6].distance = 19.22;
    planets[6].orbitalPeriod = 84.01;
    planets[6].size = 4.01;

    sprintf(planets[7].name, "Neptune");
    planets[7].distance = 30.05;
    planets[7].orbitalPeriod = 164.8;
    planets[7].size = 3.88;

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle = 0;
    }
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (2 * M_PI / planets[i].orbitalPeriod) * TIME_STEP;
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // wrap around angle
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    printf("\033[H\033[J"); // Clear the console
    printf("Simulation of the Solar System\n");
    printf("------------------------------------\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle);
        float y = planets[i].distance * sin(planets[i].angle);
        
        printf("%s: (%.2f AU, %.2f AU) - Size: %.2f\n", 
               planets[i].name, x, y, planets[i].size);
    }
    
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        drawSolarSystem(planets);
        updatePlanetPositions(planets);
        usleep(500000); // Sleep for half a second
    }

    return 0;
}