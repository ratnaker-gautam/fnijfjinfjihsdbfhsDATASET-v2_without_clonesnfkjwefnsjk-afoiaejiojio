//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLANETS 10
#define MAX_SHIPS 5
#define MAX_OBSTACLES 50

typedef struct {
    char name[20];
    int distance; // in light years
    int resources; // resources available for collection
} Planet;

typedef struct {
    char name[20];
    int fuel; // fuel level
    int shield; // shield level
} Spaceship;

typedef struct {
    char description[50];
    int dangerLevel; // level of danger presented
} Obstacle;

Planet planets[MAX_PLANETS];
Spaceship ships[MAX_SHIPS];
Obstacle obstacles[MAX_OBSTACLES];
int num_planets = 0;
int num_ships = 0;
int num_obstacles = 0;

void initializePlanets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].distance = rand() % 100 + 1; // distances between 1 and 100 light years
        planets[i].resources = rand() % 1000; // resources available
    }
    num_planets = MAX_PLANETS;
}

void initializeSpaceships() {
    for (int j = 0; j < MAX_SHIPS; j++) {
        snprintf(ships[j].name, sizeof(ships[j].name), "Ship_%d", j + 1);
        ships[j].fuel = rand() % 100 + 1; // fuel between 1 and 100
        ships[j].shield = rand() % 100 + 1; // shield between 1 and 100
    }
    num_ships = MAX_SHIPS;
}

void initializeObstacles() {
    for (int k = 0; k < MAX_OBSTACLES; k++) {
        snprintf(obstacles[k].description, sizeof(obstacles[k].description), "Obstacle_%d hazard", k + 1);
        obstacles[k].dangerLevel = rand() % 100; // danger level 0 to 99
    }
    num_obstacles = MAX_OBSTACLES;
}

void displayPlanets() {
    printf("Available Planets:\n");
    for (int i = 0; i < num_planets; i++) {
        printf("Name: %s | Distance: %d light years | Resources: %d\n", planets[i].name, planets[i].distance, planets[i].resources);
    }
}

void displaySpaceships() {
    printf("\nAvailable Spaceships:\n");
    for (int j = 0; j < num_ships; j++) {
        printf("Name: %s | Fuel: %d | Shield: %d\n", ships[j].name, ships[j].fuel, ships[j].shield);
    }
}

void displayObstacles() {
    printf("\nObstacles in Space:\n");
    for (int k = 0; k < num_obstacles; k++) {
        printf("Desc: %s | Danger Level: %d\n", obstacles[k].description, obstacles[k].dangerLevel);
    }
}

int travelToPlanet(int shipIndex, int planetIndex) {
    if(shipIndex >= num_ships || planetIndex >= num_planets) {
        printf("Traveling Error: Ship or Planet index out of bounds!\n");
        return -1;
    }

    if(ships[shipIndex].fuel < planets[planetIndex].distance) {
        printf("%s does not have enough fuel to travel to %s!\n", ships[shipIndex].name, planets[planetIndex].name);
        return -1;
    }

    ships[shipIndex].fuel -= planets[planetIndex].distance;
    printf("%s traveled to %s successfully!\n", ships[shipIndex].name, planets[planetIndex].name);
    return 0;
}

void collectResources(int shipIndex, int planetIndex) {
    if(shipIndex >= num_ships || planetIndex >= num_planets) {
        printf("Resource Collection Error: Ship or Planet index out of bounds!\n");
        return;
    }
    
    if(planets[planetIndex].resources <= 0) {
        printf("No resources available on %s!\n", planets[planetIndex].name);
        return;
    }
    
    int collected = rand() % planets[planetIndex].resources + 1; // collect random resources
    planets[planetIndex].resources -= collected;
    printf("%s collected %d resources from %s.\n", ships[shipIndex].name, collected, planets[planetIndex].name);
}

int main() {
    srand(time(0));

    initializePlanets();
    initializeSpaceships();
    initializeObstacles();

    displayPlanets();
    displaySpaceships();
    displayObstacles();

    int choice;
    do {
        printf("\nEnter action:\n");
        printf("1. Travel to Planet\n2. Collect Resources\n3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if(choice == 1) {
            int shipIndex, planetIndex;
            printf("Choose Ship index (0-%d): ", num_ships - 1);
            scanf("%d", &shipIndex);
            printf("Choose Planet index (0-%d): ", num_planets - 1);
            scanf("%d", &planetIndex);
            travelToPlanet(shipIndex, planetIndex);
        } else if(choice == 2) {
            int shipIndex, planetIndex;
            printf("Choose Ship index (0-%d): ", num_ships - 1);
            scanf("%d", &shipIndex);
            printf("Choose Planet index (0-%d): ", num_planets - 1);
            scanf("%d", &planetIndex);
            collectResources(shipIndex, planetIndex);
        }

    } while(choice != 3);
    
    printf("Exiting spaceship operations... Stay vigilant!\n");

    return 0;
}