//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define PLANETS 8
#define ITERATIONS 10

typedef struct {
    char name[20];
    double distance; // in million km
    double size;     // in kms
    double speed;    // km/s
    double angle;    // angle for position calculation
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize planets with names, distances, sizes and speeds
    sprintf(planets[0].name, "Mercury"), planets[0].distance = 57.91, planets[0].size = 0.38, planets[0].speed = 47.87;
    sprintf(planets[1].name, "Venus"), planets[1].distance = 108.2, planets[1].size = 0.95, planets[1].speed = 35.02;
    sprintf(planets[2].name, "Earth"), planets[2].distance = 149.6, planets[2].size = 1.00, planets[2].speed = 29.78;
    sprintf(planets[3].name, "Mars"), planets[3].distance = 227.9, planets[3].size = 0.53, planets[3].speed = 24.07;
    sprintf(planets[4].name, "Jupiter"), planets[4].distance = 778.6, planets[4].size = 11.21, planets[4].speed = 13.07;
    sprintf(planets[5].name, "Saturn"), planets[5].distance = 1433.5, planets[5].size = 9.45, planets[5].speed = 9.69;
    sprintf(planets[6].name, "Uranus"), planets[6].distance = 2872.5, planets[6].size = 4.01, planets[6].speed = 6.81;
    sprintf(planets[7].name, "Neptune"), planets[7].distance = 4495.1, planets[7].size = 3.88, planets[7].speed = 5.43;
}

void displayPlanets(Planet *planets) {
    for (int i = 0; i < PLANETS; i++) {
        // Shape-shifting ASCII representation based on size
        int stars = (int)(planets[i].size * 5); // Scale size to star count
        printf("%s: ", planets[i].name);
        for (int j = 0; j < stars; j++) {
            printf("*");
        }
        printf(" (Distance: %.2f million km, Speed: %.2f km/s)\n", planets[i].distance, planets[i].speed);
    }
}

void movePlanets(Planet *planets) {
    for (int i = 0; i < PLANETS; i++) {
        planets[i].angle += planets[i].speed / 1000; // Increase the angle based on speed, just for a simple model
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360; // Reset angle after a full circle
        }
    }
}

int main() {
    Planet planets[PLANETS];
    initializePlanets(planets);

    for (int t = 0; t < ITERATIONS; t++) {
        printf("\nIteration: %d\n", t + 1);
        displayPlanets(planets);
        movePlanets(planets);
        sleep(1); // Pause for 1 second between iterations
    }

    return 0;
}