//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distanceFromEarth; // in light years
    float planetSize; // in Earth equivalents
    float gravity; // in g (Earth gravity)
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float fuel; // in liters
    float speed; // in light years per year
} Spaceship;

void initializePlanets(Planet planets[], int count);
void displayPlanets(const Planet planets[], int count);
void initializeSpaceships(Spaceship ships[], int count);
void displaySpaceships(const Spaceship ships[], int count);
void travelToPlanet(Spaceship *ship, Planet *planet);
void refuelSpaceship(Spaceship *ship, float liters);

int main() {
    srand(time(NULL));
    
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];

    initializePlanets(planets, MAX_PLANETS);
    initializeSpaceships(ships, MAX_SHIPS);

    displayPlanets(planets, MAX_PLANETS);
    displaySpaceships(ships, MAX_SHIPS);

    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("\n%s is attempting to travel to %s\n", ships[i].name, planets[i % MAX_PLANETS].name);
        travelToPlanet(&ships[i], &planets[i % MAX_PLANETS]);
    }

    for (int i = 0; i < MAX_SHIPS; i++) {
        refuelSpaceship(&ships[i], 100); // Refueling 100 liters
        printf("%s has been refueled. Current fuel: %.2f liters.\n", ships[i].name, ships[i].fuel);
    }

    return 0;
}

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Alpha", "Beta", "Gamma", "Delta", "Epsilon", "Zeta", "Eta", "Theta", "Iota", "Kappa"};
    
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, MAX_NAME_LENGTH, "%s", planetNames[i]);
        planets[i].distanceFromEarth = (rand() % 100) + 1; // Distance between 1 to 100 light years
        planets[i].planetSize = (float)(rand() % 10 + 1); // Sizes between 1 to 10 Earth sizes
        planets[i].gravity = (float)(rand() % 100) / 100 + 0.5; // Gravity between 0.5g to 1.5g
    }
}

void displayPlanets(const Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    printf("Name\tDistance (ly)\tSize (Earth)\tGravity (g)\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\t\t%.2f\t\t%.2f\n", planets[i].name, planets[i].distanceFromEarth, planets[i].planetSize, planets[i].gravity);
    }
}

void initializeSpaceships(Spaceship ships[], int count) {
    const char *shipNames[] = {"Odyssey", "Discovery", "Enterprise", "Voyager", "Titan"};
    
    for (int i = 0; i < count; i++) {
        snprintf(ships[i].name, MAX_NAME_LENGTH, "%s", shipNames[i]);
        ships[i].fuel = (float)(rand() % 500 + 100); // Fuel between 100 to 600 liters
        ships[i].speed = (float)(rand() % 10 + 1); // Speed between 1 to 10 light years per year
    }
}

void displaySpaceships(const Spaceship ships[], int count) {
    printf("\nAvailable Spaceships:\n");
    printf("Name\tFuel (Liters)\tSpeed (ly/yr)\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%.2f\t\t%.2f\n", ships[i].name, ships[i].fuel, ships[i].speed);
    }
}

void travelToPlanet(Spaceship *ship, Planet *planet) {
    float travelTime = planet->distanceFromEarth / ship->speed; // in years
    float requiredFuel = travelTime * 50; // Assuming 50 liters fuel per light year

    if (ship->fuel >= requiredFuel) {
        ship->fuel -= requiredFuel;
        printf("%s traveled to %s in %.2f years. Fuel remaining: %.2f liters.\n", ship->name, planet->name, travelTime, ship->fuel);
    } else {
        printf("%s does not have enough fuel to reach %s!\n", ship->name, planet->name);
    }
}

void refuelSpaceship(Spaceship *ship, float liters) {
    ship->fuel += liters;
}