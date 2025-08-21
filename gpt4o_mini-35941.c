//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: configurable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8
#define STEPS 100

typedef struct {
    char name[20];
    double distance; // Distance from the Sun
    double speed;    // Speed of revolution
    double angle;    // Current position angle in radians
    char symbol;     // Visual representation symbol
} Planet;

void displaySolarSystem(Planet planets[], int step) {
    printf("\nStep %d\n", step);
    printf("========================================\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("Planet %s (%c) is at (%.2f, %.2f)\n", 
                planets[i].name, planets[i].symbol, x, y);
    }
    
    printf("========================================\n");
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 2 * PI) {
            planets[i].angle -= 2 * PI; // Keep angle in range [0, 2π)
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 0.39, 0.241, 0, 'M'},
        {"Venus", 0.72, 0.615, 0, 'V'},
        {"Earth", 1.00, 1.0, 0, 'E'},
        {"Mars", 1.52, 0.524, 0, 'R'},
        {"Jupiter", 5.20, 0.084, 0, 'J'},
        {"Saturn", 9.58, 0.034, 0, 'S'},
        {"Uranus", 19.22, 0.012, 0, 'U'},
        {"Neptune", 30.07, 0.006, 0, 'N'}
    };

    for (int step = 0; step < STEPS; step++) {
        displaySolarSystem(planets, step);
        updatePlanets(planets);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}