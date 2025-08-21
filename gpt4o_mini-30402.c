//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SPACESHIPS 3
#define MAX_OPTIONS 3

typedef struct {
    char name[50];
    float distance; // in light-years
    char description[256];
} Planet;

typedef struct {
    char name[50];
    int speed; // in light-years per year
    int fuel; // in gallons
} Spaceship;

typedef struct {
    Planet planets[MAX_PLANETS];
    int planetCount;
} Galaxy;

typedef struct {
    Spaceship spaceships[MAX_SPACESHIPS];
    int spaceshipCount;
} Fleet;

void initializeGalaxy(Galaxy *galaxy) {
    strcpy(galaxy->planets[0].name, "Zarathus");
    galaxy->planets[0].distance = 12.5;
    strcpy(galaxy->planets[0].description, "A desert planet with beautiful rock formations.");

    strcpy(galaxy->planets[1].name, "Aquarion");
    galaxy->planets[1].distance = 25.8;
    strcpy(galaxy->planets[1].description, "An oceanic world covered with deep blue waters.");

    strcpy(galaxy->planets[2].name, "Feloria");
    galaxy->planets[2].distance = 3.7;
    strcpy(galaxy->planets[2].description, "A lush green planet teeming with life.");

    strcpy(galaxy->planets[3].name, "Aerillia");
    galaxy->planets[3].distance = 15.0;
    strcpy(galaxy->planets[3].description, "A gas giant with beautiful cloud formations.");

    strcpy(galaxy->planets[4].name, "Pyronia");
    galaxy->planets[4].distance = 22.1;
    strcpy(galaxy->planets[4].description, "A fiery planet where lava flows freely.");

    galaxy->planetCount = MAX_PLANETS;
}

void initializeFleet(Fleet *fleet) {
    strcpy(fleet->spaceships[0].name, "Starfighter");
    fleet->spaceships[0].speed = 10;
    fleet->spaceships[0].fuel = 1000;

    strcpy(fleet->spaceships[1].name, "Warp Cruiser");
    fleet->spaceships[1].speed = 5;
    fleet->spaceships[1].fuel = 2000;

    strcpy(fleet->spaceships[2].name, "Nova Explorer");
    fleet->spaceships[2].speed = 8;
    fleet->spaceships[2].fuel = 1500;

    fleet->spaceshipCount = MAX_SPACESHIPS;
}

void displayPlanets(Galaxy *galaxy) {
    printf("List of Planets:\n");
    for (int i = 0; i < galaxy->planetCount; i++) {
        printf("%d. %s (Distance: %.1f light-years) - %s\n", i+1, galaxy->planets[i].name, galaxy->planets[i].distance, galaxy->planets[i].description);
    }
}

void displaySpaceships(Fleet *fleet) {
    printf("Available Spaceships:\n");
    for (int i = 0; i < fleet->spaceshipCount; i++) {
        printf("%d. %s (Speed: %d light-years/year, Fuel: %d gallons)\n", i+1, fleet->spaceships[i].name, fleet->spaceships[i].speed, fleet->spaceships[i].fuel);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    float travelTime = planet->distance / ship->speed; // in years
    if (ship->fuel > travelTime * 100) {
        ship->fuel -= travelTime * 100;
        printf("Traveling to %s...\n", planet->name);
        printf("Estimated travel time: %.2f years. Fuel remaining: %d gallons.\n", travelTime, ship->fuel);
    } else {
        printf("Not enough fuel to travel to %s. Please refuel.\n", planet->name);
    }
}

int main() {
    Galaxy myGalaxy;
    Fleet myFleet;

    srand(time(NULL));
    initializeGalaxy(&myGalaxy);
    initializeFleet(&myFleet);

    int choice, spaceshipChoice, planetChoice;

    while (1) {
        printf("\n--- Space Adventure Menu ---\n");
        printf("1. View Planets\n");
        printf("2. View Spaceships\n");
        printf("3. Travel to a Planet\n");
        printf("4. Exit\n");
        printf("Select an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayPlanets(&myGalaxy);
                break;
            case 2:
                displaySpaceships(&myFleet);
                break;
            case 3:
                displaySpaceships(&myFleet);
                printf("Select a spaceship (1-%d): ", myFleet.spaceshipCount);
                scanf("%d", &spaceshipChoice);
                printf("Select a planet (1-%d): ", myGalaxy.planetCount);
                scanf("%d", &planetChoice);
                if (spaceshipChoice > 0 && spaceshipChoice <= myFleet.spaceshipCount &&
                    planetChoice > 0 && planetChoice <= myGalaxy.planetCount) {
                    travelToPlanet(&myFleet.spaceships[spaceshipChoice - 1], &myGalaxy.planets[planetChoice - 1]);
                } else {
                    printf("Invalid selection. Please try again.\n");
                }
                break;
            case 4:
                printf("Thank you for exploring the galaxy! Safe travels!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}