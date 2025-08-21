//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Define a structure for celestial bodies
typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double size;     // Radius in km
    double speed;    // Orbit speed in km/s
} CelestialBody;

// Declare the celestial bodies in our Solar System
void initializeCelestialBodies(CelestialBody bodies[]) {
    strcpy(bodies[0].name, "Mercury");
    bodies[0].distance = 57.91;
    bodies[0].size = 2439.7;
    bodies[0].speed = 47.87;

    strcpy(bodies[1].name, "Venus");
    bodies[1].distance = 108.21;
    bodies[1].size = 6051.8;
    bodies[1].speed = 35.02;

    strcpy(bodies[2].name, "Earth");
    bodies[2].distance = 149.60;
    bodies[2].size = 6371.0;
    bodies[2].speed = 29.78;

    strcpy(bodies[3].name, "Mars");
    bodies[3].distance = 227.92;
    bodies[3].size = 3389.5;
    bodies[3].speed = 24.07;

    strcpy(bodies[4].name, "Jupiter");
    bodies[4].distance = 778.57;
    bodies[4].size = 69911.0;
    bodies[4].speed = 13.07;

    strcpy(bodies[5].name, "Saturn");
    bodies[5].distance = 1433.5;
    bodies[5].size = 58232.0;
    bodies[5].speed = 9.69;

    strcpy(bodies[6].name, "Uranus");
    bodies[6].distance = 2872.5;
    bodies[6].size = 25362.0;
    bodies[6].speed = 6.81;

    strcpy(bodies[7].name, "Neptune");
    bodies[7].distance = 4495.1;
    bodies[7].size = 24622.0;
    bodies[7].speed = 5.43;
}

void displaySolarSystem(CelestialBody bodies[], int count) {
    printf("\n*** A Romantic Dance of our Celestial Lovers ***\n\n");
    printf("Name\t\tDistance (Million km)\tSize (km)\tSpeed (km/s)\n");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t\t%.2f\t\t\t%.2f\t\t%.2f\n", bodies[i].name, bodies[i].distance, bodies[i].size, bodies[i].speed);
    }
}

void simulateOrbit(CelestialBody bodies[], int count) {
    printf("\n*** The Dance of Orbits Begins! ***\n");
    for (int year = 1; year <= 5; year++) {
        for (int i = 0; i < count; i++) {
            printf("%d year(s): %s is gracefully orbiting at speed %.2f km/s, distance %.2f million km from the sun.\n",
                   year, bodies[i].name, bodies[i].speed, bodies[i].distance);
            usleep(500000); // Pause for half a second to simulate time passage
        }
    }
}

int main() {
    // Array to hold celestial bodies
    CelestialBody solarSystem[8];
    
    // Initialize the celestial bodies
    initializeCelestialBodies(solarSystem);
    
    // Display the solar system
    displaySolarSystem(solarSystem, 8);
    
    // Simulate the beautiful dance of orbits
    simulateOrbit(solarSystem, 8);
    
    printf("\n*** Love among the Stars Continues... ***\n\n");
    return 0;
}