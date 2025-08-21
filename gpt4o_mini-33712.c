//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define NAME_SIZE 30
#define MAX_EXPLORATIONS 5

typedef struct {
    char name[NAME_SIZE];
    int distance; // distance from Earth in light-years
    int lifeSupported; // 1 if life supported, otherwise 0
    int resources; // resource richness on the planet (1 to 10 scale)
} Planet;

typedef struct {
    int id;
    char name[NAME_SIZE];
    int fuel;
    int explorationsLeft;
} Spaceship;

void initializePlanets(Planet planets[]) {
    const char *planetNames[MAX_PLANETS] = {
        "Zyphor", "Krypton", "Rorlax", "Vegeta", "Theris",
        "Noxis", "Xandar", "Umlath", "Fotus", "Benar"
    };

    for (int i = 0; i < MAX_PLANETS; i++) {
        strncpy(planets[i].name, planetNames[i], NAME_SIZE);
        planets[i].distance = (rand() % 100) + 1; // Distance between 1-100 light years
        planets[i].lifeSupported = rand() % 2; // Randomly support life or not
        planets[i].resources = (rand() % 10) + 1; // Resource richness 1 to 10
    }
}

void displayPlanets(Planet planets[]) {
    printf("Available Planets for Exploration:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet: %s | Distance: %d LY | Life: %s | Resources Level: %d\n",
               planets[i].name,
               planets[i].distance,
               planets[i].lifeSupported ? "Yes" : "No",
               planets[i].resources);
    }
}

Spaceship createSpaceship(int id) {
    Spaceship ship;
    ship.id = id;
    snprintf(ship.name, NAME_SIZE, "Starship-%d", id);
    ship.fuel = 100; // Initial fuel amount
    ship.explorationsLeft = MAX_EXPLORATIONS;
    return ship;
}

void explorePlanet(Spaceship *ship, Planet planet) {
    if (ship->fuel <= 0) {
        printf("Not enough fuel to explore!\n");
        return;
    }
    
    if (ship->explorationsLeft <= 0) {
        printf("No explorations left!\n");
        return;
    }
    
    printf("Exploring planet %s...\n", planet.name);
    sleep(1); // Simulating exploration time
    ship->fuel -= 20; // Fuel cost per exploration
    ship->explorationsLeft--;
    
    if (planet.lifeSupported) {
        printf("Life discovered on %s! Resources found: %d\n", planet.name, planet.resources);
    } else {
        printf("No life found on %s, but resources level is: %d\n", planet.name, planet.resources);
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);
    displayPlanets(planets);
    
    Spaceship spaceship = createSpaceship(1);
    
    while (1) {
        int choice;
        printf("\nChoose a planet to explore (0 to exit): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Returning to Earth. Safe travels!\n");
            break;
        } else if (choice < 1 || choice > MAX_PLANETS) {
            printf("Invalid choice. Please select a valid planet!\n");
            continue;
        }
        
        explorePlanet(&spaceship, planets[choice - 1]);
        
        if (spaceship.fuel <= 0) {
            printf("Out of fuel! Please return to Earth.\n");
            break;
        }
        
        printf("Current Fuel: %d | Explorations Left: %d\n", spaceship.fuel, spaceship.explorationsLeft);
    }
    
    return 0;
}