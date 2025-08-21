//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int resources;
    int distance;
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int fuel;
    int cargo_space;
} SpaceShip;

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Zarcon", "Qarxa", "Trellis", "Hydra", "Neptune"};
    
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, planetNames[i], NAME_LENGTH);
        planets[i].resources = rand() % 100 + 1; // random resources between 1 and 100
        planets[i].distance = rand() % 500 + 100; // random distance between 100 and 600 light years
    }
}

void initializeShips(SpaceShip ships[], int count) {
    const char *shipNames[] = {"Falcon", "Starcruiser", "Explorer"};
    
    for (int i = 0; i < count; i++) {
        strncpy(ships[i].name, shipNames[i], NAME_LENGTH);
        ships[i].fuel = 100; // each ship starts with 100 fuel
        ships[i].cargo_space = 50; // each ship has 50 cargo space
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s - Resources: %d, Distance: %d light years\n", 
            i + 1, planets[i].name, planets[i].resources, planets[i].distance);
    }
}

void displayShips(SpaceShip ships[], int count) {
    printf("\nAvailable Space Ships:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s - Fuel: %d, Cargo Space: %d\n", 
            i + 1, ships[i].name, ships[i].fuel, ships[i].cargo_space);
    }
}

void travelToPlanet(SpaceShip *ship, Planet *planet) {
    if (ship->fuel >= planet->distance) {
        ship->fuel -= planet->distance;
        printf("\nTraveling to %s...\n", planet->name);
        printf("Arrived at %s! You have %d fuel left.\n", planet->name, ship->fuel);
    } else {
        printf("\nNot enough fuel to reach %s! You need %d fuel.\n", planet->name, planet->distance);
    }
}

void collectResources(SpaceShip *ship, Planet *planet) {
    if (ship->cargo_space >= planet->resources) {
        ship->cargo_space -= planet->resources;
        printf("\nCollected %d resources from %s. Remaining cargo space: %d.\n", 
            planet->resources, planet->name, ship->cargo_space);
        planet->resources = 0; // all resources collected
    } else {
        printf("\nNot enough cargo space to collect resources from %s!\n", planet->name);
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    SpaceShip ships[MAX_SHIPS];
    
    initializePlanets(planets, MAX_PLANETS);
    initializeShips(ships, MAX_SHIPS);
    
    int shipChoice, planetChoice, actionChoice;
    
    while (1) {
        displayShips(ships, MAX_SHIPS);
        printf("Select a ship (1-%d) or 0 to exit: ", MAX_SHIPS);
        scanf("%d", &shipChoice);
        
        if (shipChoice == 0) break;
        if (shipChoice < 1 || shipChoice > MAX_SHIPS) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        
        SpaceShip *selectedShip = &ships[shipChoice - 1];
        
        displayPlanets(planets, MAX_PLANETS);
        printf("Select a planet to travel to (1-%d): ", MAX_PLANETS);
        scanf("%d", &planetChoice);
        
        if (planetChoice < 1 || planetChoice > MAX_PLANETS) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        
        Planet *selectedPlanet = &planets[planetChoice - 1];
        
        travelToPlanet(selectedShip, selectedPlanet);
        
        printf("Do you want to collect resources? (1 for Yes, 0 for No): ");
        scanf("%d", &actionChoice);
        
        if (actionChoice == 1) {
            collectResources(selectedShip, selectedPlanet);
        }
        
        printf("End of adventure for this journey!\n");
    }
    
    printf("Thank you for playing the Space Adventure Game!\n");
    return 0;
}