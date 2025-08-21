//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_CARGO 50

typedef struct {
    char name[30];
    int distance; // Distance from Earth (in light years)
    int resources; // Amount of resources available on planet
    int inhabitants; // Number of inhabitants
} Planet;

typedef struct {
    char name[30];
    int cargo; // Current cargo capacity
} Spacecraft;

void initializePlanets(Planet planets[]);
void displayPlanets(Planet planets[]);
void travelToPlanet(Spacecraft *ship, Planet planet);
void collectResources(Spacecraft *ship, Planet planet);
void showCargoStatus(Spacecraft ship);
void randomEvent(Spacecraft *ship);

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    Spacecraft ship = {"Star Explorer", 0};

    initializePlanets(planets);
    displayPlanets(planets);

    int choice;
    while (1) {
        printf("\nSelect a planet to travel to (0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Ending space adventure. Safe travels back to Earth!\n");
            break;
        } else if (choice < 1 || choice > MAX_PLANETS) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        travelToPlanet(&ship, planets[choice-1]);
        collectResources(&ship, planets[choice-1]);
        randomEvent(&ship);
        showCargoStatus(ship);
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Aurora Prime");
    planets[0].distance = 4;
    planets[0].resources = 30;
    planets[0].inhabitants = 5000;

    strcpy(planets[1].name, "Celestial Haven");
    planets[1].distance = 8;
    planets[1].resources = 20;
    planets[1].inhabitants = 10000;

    strcpy(planets[2].name, "Nebula Fractalis");
    planets[2].distance = 15;
    planets[2].resources = 50;
    planets[2].inhabitants = 2000;

    strcpy(planets[3].name, "Echo Terra");
    planets[3].distance = 12;
    planets[3].resources = 15;
    planets[3].inhabitants = 8000;

    strcpy(planets[4].name, "Zenith Alpha");
    planets[4].distance = 5;
    planets[4].resources = 25;
    planets[4].inhabitants = 6000;
}

void displayPlanets(Planet planets[]) {
    printf("\nPlanets Available to Explore:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s (Distance: %d light years, Resources: %d, Inhabitants: %d)\n",
               (i + 1), planets[i].name, planets[i].distance, planets[i].resources, planets[i].inhabitants);
    }
}

void travelToPlanet(Spacecraft *ship, Planet planet) {
    printf("Traveling to %s...\n", planet.name);
    printf("Distance: %d light years\n", planet.distance);
}

void collectResources(Spacecraft *ship, Planet planet) {
    int collected = 0;

    if (planet.resources <= MAX_CARGO - ship->cargo) {
        collected = planet.resources;
    } else {
        collected = MAX_CARGO - ship->cargo;
    }

    ship->cargo += collected;
    printf("Collected %d resources from %s\n", collected, planet.name);
}

void showCargoStatus(Spacecraft ship) {
    printf("Current cargo status on %s: %d resources\n", ship.name, ship.cargo);
}

void randomEvent(Spacecraft *ship) {
    int event = rand() % 3; // Generate a random event (0, 1, 2)

    switch (event) {
        case 0:
            printf("A cosmic storm approached your ship! You lost some cargo.\n");
            if (ship->cargo > 5) {
                ship->cargo -= 5;
            } else {
                ship->cargo = 0; // Cargo cannot go below zero
            }
            break;
        case 1:
            printf("You encountered a friendly space trader! You gained additional resources.\n");
            ship->cargo += 10;  // Gained additional resources
            break;
        case 2:
            printf("You found an ancient artifact! Your ship is now more valuable.\n");
            break;
    }
}