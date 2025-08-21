//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITY_COUNT 10
#define MAX_SYSTEM_FAILURES 5

typedef struct {
    char cityName[30];
    int population;
    int alienPresence; // 0 = No presence, 1 = Minor, 2 = Major
} City;

typedef struct {
    int totalCities;
    City cities[MAX_CITY_COUNT];
} Region;

void initializeRegion(Region *region) {
    region->totalCities = 0;
    const char *cityNames[MAX_CITY_COUNT] = {
        "New Haven", "Old Town", "Green Valley", "Warzone", "Silent Hills",
        "Lost City", "Echo Base", "Doomsday Town", "Ruined Sector", "Hope's End"
    };

    for (int i = 0; i < MAX_CITY_COUNT; i++) {
        strcpy(region->cities[i].cityName, cityNames[i]);
        region->cities[i].population = rand() % 10000 + 5000; // Population between 5000 and 15000
        region->cities[i].alienPresence = rand() % 3; // Random alien presence
        region->totalCities++;
    }
}

void printCityStatus(City city) {
    printf("City: %s\n", city.cityName);
    printf("Population: %d\n", city.population);
    switch (city.alienPresence) {
        case 0:
            printf("Alien Presence: None\n");
            break;
        case 1:
            printf("Alien Presence: Minor\n");
            break;
        case 2:
            printf("Alien Presence: Major\n");
            break;
    }
    printf("--------------------------\n");
}

void calculateInvasionProbability(Region *region) {
    int totalPopulation = 0;
    int totalAlive = 0;
    
    for (int i = 0; i < region->totalCities; i++) {
        totalPopulation += region->cities[i].population;
        if (region->cities[i].alienPresence == 2) {
            totalAlive += region->cities[i].population / 2; // Assuming they might survive under heavy threat
        } else if (region->cities[i].alienPresence == 1) {
            totalAlive += region->cities[i].population * 0.75; // Survive with some losses
        } else {
            totalAlive += region->cities[i].population; // No aliens, all survive
        }
    }
    
    double survivalProbability = (double)totalAlive / totalPopulation * 100;
    
    printf("Total Population: %d\n", totalPopulation);
    printf("Total Survivors: %d\n", totalAlive);
    printf("Survival Probability against Alien Invasion: %.2f%%\n", survivalProbability);
}

int main() {
    srand(time(NULL));
    Region region;
    
    printf("=== Post-Apocalyptic Alien Invasion Probability Calculator ===\n");
    initializeRegion(&region);
    
    for (int i = 0; i < region.totalCities; i++) {
        printCityStatus(region.cities[i]);
    }
    
    calculateInvasionProbability(&region);
    
    return 0;
}