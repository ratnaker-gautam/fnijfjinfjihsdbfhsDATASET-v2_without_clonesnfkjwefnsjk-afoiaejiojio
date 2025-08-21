//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_DISTANCE 1000

// Planet structure
typedef struct {
    char name[20];
    int resources;
    int danger;
    int distance;
} Planet;

// Function declarations
void generatePlanets(Planet planets[]);
void printPlanet(const Planet *planet);
int getRandomNumber(int min, int max);

int main() {
    srand(time(NULL));

    // Create an array of planets
    Planet planets[MAX_PLANETS];

    // Generate random planets
    generatePlanets(planets);

    // Print the list of planets
    printf("List of Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        if (planets[i].name[0]!= '\0') {
            printPlanet(&planets[i]);
        }
    }

    return 0;
}

// Generate random planets
void generatePlanets(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name[0] = '\0';
    }

    int numPlanets = getRandomNumber(1, MAX_PLANETS);

    for (int i = 0; i < numPlanets; i++) {
        int index = getRandomNumber(0, MAX_PLANETS - 1);
        while (planets[index].name[0]!= '\0') {
            index = getRandomNumber(0, MAX_PLANETS - 1);
        }

        strcpy(planets[index].name, "Planet ");
        int nameLength = strlen(planets[index].name);
        planets[index].name[nameLength] = (char) ('A' + i);
        planets[index].name[nameLength + 1] = '\0';

        planets[index].resources = getRandomNumber(1, 10);
        planets[index].danger = getRandomNumber(1, 10);
        planets[index].distance = getRandomNumber(1, MAX_DISTANCE);
    }
}

// Print planet information
void printPlanet(const Planet *planet) {
    printf("Name: %s\n", planet->name);
    printf("Resources: %d\n", planet->resources);
    printf("Danger: %d\n", planet->danger);
    printf("Distance: %d\n\n", planet->distance);
}

// Get a random number within the specified range
int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}