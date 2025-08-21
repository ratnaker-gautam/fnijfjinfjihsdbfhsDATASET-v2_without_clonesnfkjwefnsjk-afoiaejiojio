//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    const char *name;
    double distance;    // Distance from the sun in millions of kilometers
    double size;        // Diameter in kilometers
    double orbitSpeed;  // Speed in kilometers per hour
    double angle;       // Current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.9, 4879, 47.87, 0};
    planets[1] = (Planet){"Venus", 108.2, 12104, 35.02, 0};
    planets[2] = (Planet){"Earth", 149.6, 12742, 29.78, 0};
    planets[3] = (Planet){"Mars", 227.9, 6779, 24.07, 0};
    planets[4] = (Planet){"Jupiter", 778.6, 139822, 13.07, 0};
    planets[5] = (Planet){"Saturn", 1427, 116464, 9.69, 0};
    planets[6] = (Planet){"Uranus", 2871, 50724, 6.81, 0};
    planets[7] = (Planet){"Neptune", 4497.1, 49244, 5.43, 0};
}

void updatePositions(Planet planets[], double deltaTime) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbitSpeed * deltaTime / planets[i].distance);
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\n--- Simulation of the Solar System ---\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * PI / 180);
        double y = planets[i].distance * sin(planets[i].angle * PI / 180);
        printf("%s: Distance from Sun: %.2f million km, Position: (%.2f, %.2f), Diameter: %.0f km\n", 
                planets[i].name, planets[i].distance, x, y, planets[i].size);
    }
    printf("--------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    double deltaTime = 1.0; // in hours
    while (1) {
        updatePositions(planets, deltaTime);
        displaySolarSystem(planets);
        sleep(1); // Sleep for a second to slow down the output
    }

    return 0; // Never reached
}