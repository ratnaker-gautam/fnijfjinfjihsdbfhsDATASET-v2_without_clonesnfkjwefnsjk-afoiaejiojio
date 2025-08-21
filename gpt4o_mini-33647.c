//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int shields;
    int experience;
} Spaceship;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
} Planet;

void initializeShips(Spaceship ships[], int count);
void initializePlanets(Planet planets[], int count);
void displayShips(Spaceship ships[], int count);
void displayPlanets(Planet planets[], int count);
void travelToPlanet(Spaceship *ship, Planet *planet);
int gatherResources(Spaceship *ship, Planet *planet);
void displayStatus(Spaceship ship);
void encounterAlien(Spaceship *ship);

int main() {
    srand(time(NULL));

    Spaceship playerShip;
    strcpy(playerShip.name, "Star Voyager");
    playerShip.fuel = 100;
    playerShip.shields = 50;
    playerShip.experience = 0;

    Planet planets[MAX_PLANETS];
    initializePlanets(planets, MAX_PLANETS);

    printf("Welcome to the Space Adventure!\n");
    printf("You are piloting the %s.\n", playerShip.name);
    
    int option = 0;
    while (1) {
        printf("\n1. Display Ships\n2. Display Planets\n3. Travel to Planet\n4. View Status\n5. Encounter Alien\n6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                displayShips(&playerShip, 1);
                break;
            case 2:
                displayPlanets(planets, MAX_PLANETS);
                break;
            case 3: {
                int planetIndex;
                printf("Enter planet index to travel to (0 to %d): ", MAX_PLANETS - 1);
                scanf("%d", &planetIndex);
                if (planetIndex >= 0 && planetIndex < MAX_PLANETS) {
                    travelToPlanet(&playerShip, &planets[planetIndex]);
                } else {
                    printf("Invalid planet index!\n");
                }
                break;
            }
            case 4:
                displayStatus(playerShip);
                break;
            case 5:
                encounterAlien(&playerShip);
                break;
            case 6:
                printf("Thank you for playing!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}

void initializeShips(Spaceship ships[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(ships[i].name, "Ship_%d", i + 1);
        ships[i].fuel = rand() % 100 + 50;
        ships[i].shields = rand() % 50 + 10;
        ships[i].experience = 0;
    }
}

void initializePlanets(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(planets[i].name, "Planet_%d", i + 1);
        planets[i].resources = rand() % 200 + 50;
    }
}

void displayShips(Spaceship ships[], int count) {
    printf("Available Ships:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Fuel: %d, Shields: %d, Experience: %d\n", 
               ships[i].name, ships[i].fuel, ships[i].shields, ships[i].experience);
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("Known Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Resources: %d\n", 
               planets[i].name, planets[i].resources);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    if (ship->fuel >= 20) {
        ship->fuel -= 20;
        printf("Traveling to %s...\n", planet->name);
        int resourcesGathered = gatherResources(ship, planet);
        printf("You gathered %d resources from %s!\n", resourcesGathered, planet->name);
    } else {
        printf("Not enough fuel to travel!\n");
    }
}

int gatherResources(Spaceship *ship, Planet *planet) {
    int resourcesGathered = rand() % (planet->resources / 2);
    planet->resources -= resourcesGathered;
    ship->experience += resourcesGathered / 10; // Gain experience based on resources gathered
    return resourcesGathered;
}

void displayStatus(Spaceship ship) {
    printf("Current Status of %s:\n", ship.name);
    printf("Fuel: %d\n", ship.fuel);
    printf("Shields: %d\n", ship.shields);
    printf("Experience: %d\n", ship.experience);
}

void encounterAlien(Spaceship *ship) {
    printf("You encountered an alien ship!\n");
    int alienPower = rand() % 100;
    if (alienPower < ship->shields) {
        printf("You successfully defended against the alien attack!\n");
    } else {
        printf("You were damaged in the attack. Shields reduce by 10.\n");
        ship->shields = ship->shields > 10 ? ship->shields - 10 : 0;
    }
}