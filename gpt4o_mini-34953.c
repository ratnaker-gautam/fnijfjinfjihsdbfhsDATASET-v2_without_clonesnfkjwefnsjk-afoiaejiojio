//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_PLANETS 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int resources;
} Ship;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int inhabitants;
    int hasResource;
} Planet;

void initializePlanets(Planet planets[]) {
    const char *planetNames[] = {"Cyberia", "Neonexus", "Byteworld", "Glitchtopia", "Synthwave", 
                                "Datahome", "Pixeloria", "ZeroPoint", "Mechhaven", "Darkweb"};

    for (int i = 0; i < MAX_PLANETS; i++) {
        strncpy(planets[i].name, planetNames[i], MAX_NAME_LENGTH);
        planets[i].inhabitants = rand() % 5000;
        planets[i].hasResource = rand() % 2; // 0 or 1
    }
}

void printShipStatus(Ship *ship) {
    printf("Ship Status:\n");
    printf("Name: %s\n", ship->name);
    printf("Fuel: %d\n", ship->fuel);
    printf("Resources: %d\n\n", ship->resources);
}

void printPlanets(Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("[%d] %s - Inhabitants: %d%s\n", i + 1, planets[i].name, 
                planets[i].inhabitants, planets[i].hasResource ? " (Resource available)" : "");
    }
    printf("\n");
}

void travelToPlanet(Ship *ship, Planet *planet) {
    if (ship->fuel < 10) {
        printf("Not enough fuel to travel!\n");
        return;
    }
    
    ship->fuel -= 10; // Travel costs fuel
    printf("Traveling to %s...\n", planet->name);
    
    if (planet->hasResource) {
        printf("Resources found on %s! Collecting...\n", planet->name);
        ship->resources += 20; // Collect resources
        planet->hasResource = 0; // Resource is now collected
        printf("Resources collected! Total resources: %d\n", ship->resources);
    } else {
        printf("No resources found on %s.\n", planet->name);
    }
}

void displayMenu() {
    printf("What would you like to do?\n");
    printf("1. Check Ship Status\n");
    printf("2. Travel to a Planet\n");
    printf("3. Exit Game\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Ship ship = {"Neon Raider", 50, 0};
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    int choice;
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printShipStatus(&ship);
                break;
            case 2:
                printPlanets(planets, MAX_PLANETS);
                printf("Select a planet (1-%d): ", MAX_PLANETS);
                int planetChoice;
                scanf("%d", &planetChoice);
                
                if (planetChoice < 1 || planetChoice > MAX_PLANETS) {
                    printf("Invalid choice. Please choose a valid planet number.\n");
                } else {
                    travelToPlanet(&ship, &planets[planetChoice - 1]);
                }
                break;
            case 3:
                printf("Exiting game. Safe travels, Captain!\n");
                return 0;
            default:
                printf("Invalid option! Try again.\n");
        }
        printf("\n");
    }

    return 0;
}