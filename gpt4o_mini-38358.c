//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SPACESHIPS 3

typedef struct {
    char name[30];
    int fuel;
    int cargo;
    int shields;
} Spaceship;

typedef struct {
    char name[30];
    int distance; // Distance from Earth in light-years
    int resources; // Resources available on the planet
    int dangers; // Potential dangers on the planet
} Planet;

void initializeSpaceships(Spaceship spaceships[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(spaceships[i].name, "Spaceship_%d", i + 1);
        spaceships[i].fuel = 100; // starting with 100 fuel units
        spaceships[i].cargo = 0; // starting with no cargo
        spaceships[i].shields = 50; // starting with 50 shields
    }
}

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Zyphor", "Kalan", "Xregan", "Pular", "Nebulon"};

    for (int i = 0; i < count; i++) {
        strcpy(planets[i].name, planetNames[i]);
        planets[i].distance = (rand() % 50) + 1; // Distance between 1 to 50 light-years
        planets[i].resources = (rand() % 100) + 1; // Resources between 1 to 100
        planets[i].dangers = (rand() % 100) + 1; // Dangers between 1 to 100
    }
}

void travel(Spaceship *ship, Planet *planet) {
    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to travel to %s!\n", planet->name);
        return;
    }
    
    ship->fuel -= planet->distance;
    printf("Traveling to %s...\n", planet->name);
    printf("Arrived at %s! Resources available: %d\n", planet->name, planet->resources);
}

void explore(Spaceship *ship, Planet *planet) {
    if (rand() % 100 < planet->dangers) {
        printf("Danger encountered on %s! Losing shields!\n", planet->name);
        ship->shields -= 20; // lose 20 shields upon danger
    }

    if (ship->shields < 0) {
        printf("Your spaceship has been destroyed due to inadequate shields!\n");
        exit(0);
    }

    int resourcesGained = (rand() % planet->resources) + 1;
    ship->cargo += resourcesGained;
    planet->resources -= resourcesGained;

    printf("Explored %s and collected %d resources!\n", planet->name, resourcesGained);
}

void status(Spaceship *ship) {
    printf("\n--- Spaceship Status ---\n");
    printf("Name: %s\n", ship->name);
    printf("Fuel: %d\n", ship->fuel);
    printf("Cargo: %d\n", ship->cargo);
    printf("Shields: %d\n", ship->shields);
    printf("------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed for randomness 
    Spaceship spaceships[MAX_SPACESHIPS];
    Planet planets[MAX_PLANETS];

    initializeSpaceships(spaceships, MAX_SPACESHIPS);
    initializePlanets(planets, MAX_PLANETS);

    int choice, activeShip = 0;

    while (1) {
        printf("\n--- Space Adventure Menu ---\n");
        printf("1. Select Spaceship\n");
        printf("2. Travel to Planet\n");
        printf("3. Explore Planet\n");
        printf("4. Check Spaceship Status\n");
        printf("5. Exit\n");
        printf("----------------------------\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Select your spaceship (1-%d): ", MAX_SPACESHIPS);
                scanf("%d", &activeShip);
                if (activeShip < 1 || activeShip > MAX_SPACESHIPS) {
                    printf("Invalid spaceship selection! Try again.\n");
                    activeShip = 0;
                }
                break;
            case 2:
                if (activeShip == 0) {
                    printf("Select a spaceship first!\n");
                    break;
                }
                for (int i = 0; i < MAX_PLANETS; i++) {
                    printf("%d. %s (Distance: %d light-years)\n", i + 1, planets[i].name, planets[i].distance);
                }
                printf("Choose a planet to travel to (1-%d): ", MAX_PLANETS);
                int planetChoice;
                scanf("%d", &planetChoice);
                if (planetChoice >= 1 && planetChoice <= MAX_PLANETS) {
                    travel(&spaceships[activeShip - 1], &planets[planetChoice - 1]);
                } else {
                    printf("Invalid planet selection!\n");
                }
                break;
            case 3:
                if (activeShip == 0) {
                    printf("Select a spaceship first!\n");
                    break;
                }
                printf("Select the planet to explore (1-%d): ", MAX_PLANETS);
                scanf("%d", &planetChoice);
                if (planetChoice >= 1 && planetChoice <= MAX_PLANETS) {
                    explore(&spaceships[activeShip - 1], &planets[planetChoice - 1]);
                } else {
                    printf("Invalid planet selection!\n");
                }
                break;
            case 4:
                if (activeShip != 0) {
                    status(&spaceships[activeShip - 1]);
                } else {
                    printf("Select a spaceship to check its status!\n");
                }
                break;
            case 5:
                printf("Exiting Space Adventure. Safe travels, explorer!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
                break;
        }
    }

    return 0;
}