//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define MAX_PLANETS 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    char description[100];
    int resources;
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int resources;
} Spaceship;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphora");
    strcpy(planets[0].description, "A blue planet rich in water.");
    planets[0].resources = 100;

    strcpy(planets[1].name, "Xerath");
    strcpy(planets[1].description, "A rocky desert planet with hidden caves.");
    planets[1].resources = 60;

    strcpy(planets[2].name, "Feloros");
    strcpy(planets[2].description, "A lush green planet with abundant flora.");
    planets[2].resources = 80;

    strcpy(planets[3].name, "Qthara");
    strcpy(planets[3].description, "An icy world where food is scarce.");
    planets[3].resources = 30;

    strcpy(planets[4].name, "Tyrion");
    strcpy(planets[4].description, "A planet of ancient ruins filled with mysteries.");
    planets[4].resources = 50;
}

void displayPlanet(Planet planet) {
    printf("\nPlanet: %s\n", planet.name);
    printf("Description: %s\n", planet.description);
    printf("Resources available: %d\n", planet.resources);
}

void explorePlanet(Spaceship *ship, Planet *planet) {
    if (planet->resources > 0) {
        int collected = rand() % (planet->resources + 1);
        ship->resources += collected;
        planet->resources -= collected;
        printf("You explored %s and collected %d resources!\n", planet->name, collected);
    } else {
        printf("No resources left on %s to collect!\n", planet->name);
    }
}

void displayStatus(Spaceship ship) {
    printf("\nSpaceship Name: %s\n", ship.name);
    printf("Health: %d\n", ship.health);
    printf("Total Resources: %d\n", ship.resources);
}

int main() {
    srand(time(NULL));

    Spaceship ship = {"Star Voyager", 100, 0};
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    int choice;
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("\n=== Welcome to Space Adventure! ===");
        printf("\nYou have reached planet: %s", planets[i].name);
        displayPlanet(planets[i]);
        displayStatus(ship);
        
        printf("\nWhat would you like to do?");
        printf("\n1. Explore\n2. Move to next planet\n3. Check status\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                explorePlanet(&ship, &planets[i]);
                break;
            case 2:
                printf("Moving to the next planet...\n");
                break;
            case 3:
                displayStatus(ship);
                break;
            case 4:
                printf("Thank you for playing, %s. Safe travels!\n", ship.name);
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    printf("\nYou have explored all the planets! Well done, %s!\n", ship.name);
    return 0;
}