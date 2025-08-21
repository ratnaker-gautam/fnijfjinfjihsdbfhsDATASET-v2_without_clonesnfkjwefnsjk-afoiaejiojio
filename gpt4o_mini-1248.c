//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_ITERATIONS 300

typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double size; // Diameter in km
    double speed; // Speed of rotation in km/h
    double angle; // Angle to denote position in orbit
} Planet;

void initializeSolarSystem(Planet planets[]);
void simulateOrbit(Planet planets[], int iterations);
void displayPlanets(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    
    // Initialize the Solar System
    initializeSolarSystem(planets);
    
    int iterations = 0;
    while (iterations < MAX_ITERATIONS) {
        printf("\nIteration: %d\n", iterations + 1);
        displayPlanets(planets);
        simulateOrbit(planets, iterations);
        sleep(2); // Delay for 2 seconds to observe changes
        iterations++;
    }
    
    printf("Paranoia Alert: Simulation finished. Watch for anomalies...\n");
    return 0;
}

void initializeSolarSystem(Planet planets[]) {
    // Defining the planets
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 4879;
    planets[0].speed = 47400;
    planets[0].angle = rand() % 360;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.21;
    planets[1].size = 12104;
    planets[1].speed = 35000;
    planets[1].angle = rand() % 360;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 12742;
    planets[2].speed = 29300;
    planets[2].angle = rand() % 360;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.92;
    planets[3].size = 6779;
    planets[3].speed = 24000;
    planets[3].angle = rand() % 360;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.57;
    planets[4].size = 139820;
    planets[4].speed = 13000;
    planets[4].angle = rand() % 360;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1426.66;
    planets[5].size = 116460;
    planets[5].speed = 9700;
    planets[5].angle = rand() % 360;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2870.99;
    planets[6].size = 50724;
    planets[6].speed = 6800;
    planets[6].angle = rand() % 360;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4495.06;
    planets[7].size = 49244;
    planets[7].speed = 5400;
    planets[7].angle = rand() % 360;
}

void simulateOrbit(Planet planets[], int iteration) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the new angle based on speed and iteration
        planets[i].angle += (planets[i].speed / 1000) * (iteration + 1); 
        
        // Normalize the angle to stay within 0-360 degrees
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }
    }
}

void displayPlanets(const Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Display planet information
        printf("%s: Distance = %.2f million km, Size = %.2f km, Speed = %.2f km/h, Angle = %.2f degrees\n",
            planets[i].name, 
            planets[i].distance, 
            planets[i].size, 
            planets[i].speed, 
            planets[i].angle);
    }
    printf("Check surroundings: Do not trust what you see in the skies...\n");
}