//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_VEHICLES 3
#define MAX_CAPACITY 100

typedef struct {
    char name[30];
    int resources;  // Amount of resources
    int dangerLevel; // Level of danger, 1-10
} Planet;

typedef struct {
    char name[30];
    int capacity;  // Maximum cargo the vehicle can carry
    int travelCost; // Cost of traveling to a planet
} Vehicle;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Planet X");
    planets[0].resources = 80;
    planets[0].dangerLevel = 5;

    strcpy(planets[1].name, "Planet Y");
    planets[1].resources = 50;
    planets[1].dangerLevel = 2;

    strcpy(planets[2].name, "Planet Z");
    planets[2].resources = 150;
    planets[2].dangerLevel = 8;

    strcpy(planets[3].name, "Planet A");
    planets[3].resources = 20;
    planets[3].dangerLevel = 6;

    strcpy(planets[4].name, "Planet B");
    planets[4].resources = 200;
    planets[4].dangerLevel = 3;
}

void initializeVehicles(Vehicle vehicles[]) {
    strcpy(vehicles[0].name, "Explorer");
    vehicles[0].capacity = 50;
    vehicles[0].travelCost = 100;

    strcpy(vehicles[1].name, "Voyager");
    vehicles[1].capacity = 75;
    vehicles[1].travelCost = 150;

    strcpy(vehicles[2].name, "Galactic Cruiser");
    vehicles[2].capacity = 100;
    vehicles[2].travelCost = 200;
}

void displayPlanets(Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | Resources: %d | Danger Level: %d\n", 
               i + 1, planets[i].name, planets[i].resources, planets[i].dangerLevel);
    }
}

void displayVehicles(Vehicle vehicles[], int count) {
    printf("Available Vehicles:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s | Capacity: %d | Travel Cost: %d\n", 
               i + 1, vehicles[i].name, vehicles[i].capacity, vehicles[i].travelCost);
    }
}

int simulateTravel(Planet *planet, Vehicle *vehicle) {
    if (vehicle->capacity < planet->resources) {
        printf("Not enough capacity to carry resources from %s.\n", planet->name);
        return 0;
    }

    // Danger impact on resources
    srand(time(0));
    int dangerImpact = rand() % (planet->dangerLevel + 1);
    printf("Traveling to %s... Encountered %d danger impact!\n", planet->name, dangerImpact);

    // Adjust resources after danger impact
    planet->resources -= dangerImpact;

    if (planet->resources < 0) {
        planet->resources = 0;
    }

    printf("Successfully collected resources from %s! Remaining resources: %d\n", 
            planet->name, planet->resources);
    
    return 1;
}

int main() {
    Planet planets[MAX_PLANETS];
    Vehicle vehicles[MAX_VEHICLES];
    int selectedPlanetIndex, selectedVehicleIndex;

    initializePlanets(planets);
    initializeVehicles(vehicles);

    while (1) {
        displayPlanets(planets, MAX_PLANETS);
        displayVehicles(vehicles, MAX_VEHICLES);

        printf("Select a planet (1-%d) to travel to (0 to exit): ", MAX_PLANETS);
        scanf("%d", &selectedPlanetIndex);
        if (selectedPlanetIndex == 0) break; // Exit condition

        if (selectedPlanetIndex < 1 || selectedPlanetIndex > MAX_PLANETS) {
            printf("Invalid planet selection, please try again.\n");
            continue;
        }

        printf("Select a vehicle (1-%d): ", MAX_VEHICLES);
        scanf("%d", &selectedVehicleIndex);
        
        if (selectedVehicleIndex < 1 || selectedVehicleIndex > MAX_VEHICLES) {
            printf("Invalid vehicle selection, please try again.\n");
            continue;
        }

        // Simulate travel
        simulateTravel(&planets[selectedPlanetIndex - 1], &vehicles[selectedVehicleIndex - 1]);
    }

    printf("Thank you for playing the Space Adventure!\n");
    return 0;
}