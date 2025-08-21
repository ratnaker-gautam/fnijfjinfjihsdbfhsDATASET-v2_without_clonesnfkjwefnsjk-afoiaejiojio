//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAME_LEN 20
#define MAX_VOYAGERS 5

typedef struct {
    char name[MAX_NAME_LEN];
    int distance; // in light years
    char resource[MAX_NAME_LEN];
} Planet;

typedef struct {
    char name[MAX_NAME_LEN];
    int fuel; // in units
    int explorationPoints; // keeps track of exploration success
} Voyager;

void initializePlanets(Planet planets[], int count);
void initializeVoyagers(Voyager voyagers[], int count);
void displayPlanets(Planet planets[], int count);
void displayVoyagers(Voyager voyagers[], int count);
void explorePlanet(Voyager *voyager, Planet *planet);
int travel(Voyager *voyager, Planet *planet);
void printVoyagerStatus(Voyager *voyager);

int main() {
    Planet planets[MAX_PLANETS];
    Voyager voyagers[MAX_VOYAGERS];

    srand(time(NULL));
    initializePlanets(planets, MAX_PLANETS);
    initializeVoyagers(voyagers, MAX_VOYAGERS);

    printf("Welcome to the Space Adventure Game!\n");
    displayPlanets(planets, MAX_PLANETS);
    displayVoyagers(voyagers, MAX_VOYAGERS);

    for (int i = 0; i < MAX_VOYAGERS; i++) {
        printf("\n%s is setting off on an adventure!\n", voyagers[i].name);
        for (int j = 0; j < MAX_PLANETS; j++) {
            if (travel(&voyagers[i], &planets[j])) {
                explorePlanet(&voyagers[i], &planets[j]);
                printVoyagerStatus(&voyagers[i]);
            } else {
                printf("%s does not have enough fuel to reach %s.\n", voyagers[i].name, planets[j].name);
            }
        }
    }

    printf("End of adventure!\n");
    return 0;
}

void initializePlanets(Planet planets[], int count) {
    const char *planet_names[] = {"Zarconia", "Blurron", "Floeon", "Yarvus", "Treptar"};
    const char *resources[] = {"Gold", "Water", "Oxygen", "Gemstones", "Hydrocarbons"};

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].distance = rand() % 50 + 1; // Random distance between 1 and 50 light years
        strcpy(planets[i].resource, resources[i]);
    }
}

void initializeVoyagers(Voyager voyagers[], int count) {
    const char *voyager_names[] = {"Voyager1", "Explorer", "Starfinder", "Galactica", "Questor"};

    for (int i = 0; i < count; i++) {
        strcpy(voyagers[i].name, voyager_names[i]);
        voyagers[i].fuel = 100; // Each voyager starts with 100 units of fuel
        voyagers[i].explorationPoints = 0;
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets to Explore:\n");
    for (int i = 0; i < count; i++) {
        printf("Planet: %s, Distance: %d light years, Resource: %s\n",
               planets[i].name, planets[i].distance, planets[i].resource);
    }
}

void displayVoyagers(Voyager voyagers[], int count) {
    printf("\nVoyagers Ready for Exploration:\n");
    for (int i = 0; i < count; i++) {
        printf("Voyager Name: %s, Fuel: %d, Exploration Points: %d\n",
               voyagers[i].name, voyagers[i].fuel, voyagers[i].explorationPoints);
    }
}

int travel(Voyager *voyager, Planet *planet) {
    if (voyager->fuel >= planet->distance) {
        voyager->fuel -= planet->distance; // Reduce fuel by the distance to the planet
        return 1;
    }
    return 0;
}

void explorePlanet(Voyager *voyager, Planet *planet) {
    int success = rand() % 2; // Random success or failure
    if (success) {
        voyager->explorationPoints += 10; // Reward points for successful exploration
        printf("%s explored %s successfully and found %s!\n", voyager->name, planet->name, planet->resource);
    } else {
        printf("%s attempted to explore %s but failed.\n", voyager->name, planet->name);
    }
}

void printVoyagerStatus(Voyager *voyager) {
    printf("%s's current status: Fuel left: %d, Exploration Points: %d\n", 
           voyager->name, voyager->fuel, voyager->explorationPoints);
}