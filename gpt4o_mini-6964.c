//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_COLONIES 10

typedef struct {
    char name[30];
    int population;
    float resources;
} Colony;

typedef struct {
    char name[30];
    int speed; // Speed in light years per hour
    int fuel;  // Fuel in units
} SpaceShip;

typedef struct {
    char name[30];
    Colony colonies[MAX_COLONIES];
    int num_colonies;
} Planet;

void initializePlanets(Planet planets[], int num_planets);
void initializeSpaceShips(SpaceShip ships[], int num_ships);
void explorePlanet(Planet *planet);
void displayPlanetInfo(const Planet *planet);

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    SpaceShip ships[MAX_SHIPS];

    initializePlanets(planets, MAX_PLANETS);
    initializeSpaceShips(ships, MAX_SHIPS);

    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Exploring Planet: %s\n", planets[i].name);
        explorePlanet(&planets[i]);
        displayPlanetInfo(&planets[i]);
        printf("\n");
    }

    return 0;
}

void initializePlanets(Planet planets[], int num_planets) {
    const char *names[] = {"Zeta Prime", "Alpha Centauri", "Beta Vortex", "Gamma Phi", "Omega Sector"};
    for (int i = 0; i < num_planets; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].num_colonies = rand() % (MAX_COLONIES + 1); // Randomize the number of colonies
        
        for (int j = 0; j < planets[i].num_colonies; j++) {
            sprintf(planets[i].colonies[j].name, "Colony %d", j + 1);
            planets[i].colonies[j].population = rand() % 10000 + 1000; // Random population
            planets[i].colonies[j].resources = (float)(rand() % 10000) / 10; // Random resources
        }
    }
}

void initializeSpaceShips(SpaceShip ships[], int num_ships) {
    const char *names[] = {"Star Cruiser", "Galactic Explorer", "Nebula Voyager"};
    for (int i = 0; i < num_ships; i++) {
        strcpy(ships[i].name, names[i]);
        ships[i].speed = rand() % 100 + 50; // Random speed
        ships[i].fuel = rand() % 1000 + 500; // Random fuel
    }
}

void explorePlanet(Planet *planet) {
    printf("Exploration of %s initiated...\n", planet->name);
    
    for (int i = 0; i < planet->num_colonies; i++) {
        printf("Investigating %s...\n", planet->colonies[i].name);
        if (rand() % 2) {
            printf("Found resources: %.2f\n", planet->colonies[i].resources);
        } else {
            printf("No resources found, but the population is %d.\n", planet->colonies[i].population);
        }
    }
}

void displayPlanetInfo(const Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Number of Colonies: %d\n", planet->num_colonies);
    for (int i = 0; i < planet->num_colonies; i++) {
        printf(" - Colony Name: %s, Population: %d, Resources: %.2f\n",
               planet->colonies[i].name,
               planet->colonies[i].population,
               planet->colonies[i].resources);
    }
}