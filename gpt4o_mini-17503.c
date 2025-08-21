//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: enthusiastic
#include <stdio.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 3

// Structure to hold planet information
typedef struct {
    char name[20];
    float distance; // distance from the Sun
    float speed;    // speed of orbital rotation
    float angle;    // current angle of orbit
} Planet;

// Function prototypes
void initializePlanets(Planet planets[]);
void printSolarSystem(Planet planets[]);
void updatePlanets(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        printSolarSystem(planets);
        updatePlanets(planets);
        usleep(200000); // Sleep for 0.2 seconds to control the speed of the simulation
    }

    return 0;
}

// Function to initialize planet data
void initializePlanets(Planet planets[]) {
    // Define the planets
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 5;  // arbitrary units
    planets[0].speed = 0.24;   // relative speed
    planets[0].angle = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 7;  
    planets[1].speed = 0.615;  
    planets[1].angle = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 10;  
    planets[2].speed = 1.0;    
    planets[2].angle = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 12;  
    planets[3].speed = 1.88;  
    planets[3].angle = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 18;  
    planets[4].speed = 11.86;  
    planets[4].angle = 0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 22;  
    planets[5].speed = 29.46; 
    planets[5].angle = 0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 30;  
    planets[6].speed = 84.01;  
    planets[6].angle = 0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 36;  
    planets[7].speed = 164.79;  
    planets[7].angle = 0;
}

// Function to print the current state of the solar system
void printSolarSystem(Planet planets[]) {
    // Clear the console
    printf("\033[H\033[J");
    printf("✦✦✦ Welcome to the Solar System Simulation! ✦✦✦\n\n");
    printf("          ☼\n"); // Representing the Sun
    printf("        ☆☆\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate position using polar coordinates
        int x = (int)(planets[i].distance * cos(planets[i].angle));
        int y = (int)(planets[i].distance * sin(planets[i].angle));

        // Print the planet
        printf("%s is at (%3d, %3d)  \n", planets[i].name, x, y);
    }
    printf("\nPress Ctrl+C to exit the simulation.\n");
}

// Function to update each planet's angle
void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed * 0.01); // Update angle based on speed
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= (2 * M_PI); // Wrap around the angle
        }
    }
}