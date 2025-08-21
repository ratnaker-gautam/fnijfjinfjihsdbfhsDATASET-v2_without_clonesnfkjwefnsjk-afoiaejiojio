//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <unistd.h> // For sleep function

#define PI 3.14159
#define NUM_PLANETS 8
#define SIMULATION_STEPS 360 // Simulates one full rotation

typedef struct {
    const char *name;
    float distance; // distance from the sun in arbitrary units
    float speed; // speed of revolution in degrees per step
    float angle; // current angle of revolution
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet) {.name = "Mercury", .distance = 0.39, .speed = 4.15, .angle = 0};
    planets[1] = (Planet) {.name = "Venus", .distance = 0.72, .speed = 1.62, .angle = 0};
    planets[2] = (Planet) {.name = "Earth", .distance = 1.0, .speed = 1.0, .angle = 0};
    planets[3] = (Planet) {.name = "Mars", .distance = 1.52, .speed = 0.53, .angle = 0};
    planets[4] = (Planet) {.name = "Jupiter", .distance = 5.20, .speed = 0.08, .angle = 0};
    planets[5] = (Planet) {.name = "Saturn", .distance = 9.58, .speed = 0.03, .angle = 0};
    planets[6] = (Planet) {.name = "Uranus", .distance = 19.22, .speed = 0.013, .angle = 0};
    planets[7] = (Planet) {.name = "Neptune", .distance = 30.07, .speed = 0.005, .angle = 0};
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle after a full revolution
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\n--- Solar System Simulation ---\n\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle * PI / 180);
        float y = planets[i].distance * sin(planets[i].angle * PI / 180);
        printf("%s: Distance = %.2f AU, Angle = %.2f°, Position = (%.2f, %.2f)\n",
               planets[i].name, planets[i].distance, planets[i].angle, x, y);
    }
    printf("\n-------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        displaySolarSystem(planets);
        updatePlanets(planets);
        usleep(200000); // Sleep for a short duration (0.2 seconds)
    }

    printf("Simulation complete!\n");
    return 0;
}