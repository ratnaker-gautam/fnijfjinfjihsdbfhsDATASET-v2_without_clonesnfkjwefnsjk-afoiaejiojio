//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
#include <stdio.h>
#include <math.h>
#include <unistd.h> // For sleep function

#define SUN_RADIUS 5
#define PLANET_COUNT 8
#define SIMULATION_STEPS 360
#define ORBIT_RADIUS_MULTIPLIER 10

typedef struct {
    char name[20];
    double distanceFromSun;
    double speed; // degrees per simulation step
    double angle; // current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with their distance from the sun and speed
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distanceFromSun = 0.39 * ORBIT_RADIUS_MULTIPLIER;
    planets[0].speed = 4.74;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distanceFromSun = 0.72 * ORBIT_RADIUS_MULTIPLIER;
    planets[1].speed = 3.50;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distanceFromSun = 1.0 * ORBIT_RADIUS_MULTIPLIER;
    planets[2].speed = 2.98;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distanceFromSun = 1.52 * ORBIT_RADIUS_MULTIPLIER;
    planets[3].speed = 2.41;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distanceFromSun = 5.20 * ORBIT_RADIUS_MULTIPLIER;
    planets[4].speed = 1.31;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distanceFromSun = 9.58 * ORBIT_RADIUS_MULTIPLIER;
    planets[5].speed = 0.97;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distanceFromSun = 19.22 * ORBIT_RADIUS_MULTIPLIER;
    planets[6].speed = 0.68;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distanceFromSun = 30.05 * ORBIT_RADIUS_MULTIPLIER;
    planets[7].speed = 0.54;
}

void printSolarSystem(Planet planets[]) {
    printf("\nSolar System Simulation:\n");
    printf("%-*s  Distance From Sun  Angle\n", 15, "Planet");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < PLANET_COUNT; i++) {
        printf("%-*s  %.2f AU             %.2f degrees\n", 
               15, planets[i].name, planets[i].distanceFromSun/ORBIT_RADIUS_MULTIPLIER, planets[i].angle);
    }
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle after a full orbit
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    printf("\033[H\033[J"); // Clear the console (Linux compatible)
    printf("Solar System:\n");

    for (int i = 0; i < PLANET_COUNT; i++) {
        int posX = (int)(planets[i].distanceFromSun * cos(planets[i].angle * M_PI / 180));
        int posY = (int)(planets[i].distanceFromSun * sin(planets[i].angle * M_PI / 180));

        // Plotting the position of the planets
        printf("%s: (%d, %d)\n", planets[i].name, posX, posY);
    }
    printf("Sun: (0, 0)\n\n");
}

int main() {
    Planet planets[PLANET_COUNT];
    initializePlanets(planets);

    // Simulation for defined number of steps
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printSolarSystem(planets);
        drawSolarSystem(planets);
        sleep(1); // Sleep for a second for better visualization
        updatePlanets(planets);
    }

    return 0;
}