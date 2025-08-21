//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_YEAR 2023
#define MIN_YEAR 2000

typedef struct {
    char name[20];
    int population;
    int alienSightings;
} City;

double calculateProbability(City city) {
    double baseProbability = 0.01;
    double populationFactor = (double)city.population / 1000000.0;
    double sightingsFactor = (double)city.alienSightings / 10.0;

    double probability = baseProbability + (0.02 * populationFactor) + (0.05 * sightingsFactor);

    if (probability > 1.0) {
        probability = 1.0;  // Cap probability at 100%
    }
    return probability;
}

void displayReport(City cities[], int cityCount) {
    printf("\n--- Alien Invasion Probability Report ---\n");
    for (int i = 0; i < cityCount; i++) {
        double probability = calculateProbability(cities[i]);
        printf("City: %s | Population: %d | Alien Sightings: %d | Invasion Probability: %.2f%%\n",
               cities[i].name, cities[i].population, cities[i].alienSightings, probability * 100);
    }
    printf("------------------------------------------\n");
}

void populateCities(City cities[], int cityCount) {
    const char *cityNames[MAX_CITIES] = {
        "Gotham", "Metropolis", "Star City", "Central City", "Pittsburgh",
        "Los Angeles", "Chicago", "New York", "Miami", "Seattle"
    };
    
    srand(time(NULL)); // Seed for randomness

    for (int i = 0; i < cityCount; i++) {
        snprintf(cities[i].name, sizeof(cities[i].name), "%s", cityNames[i]);
        cities[i].population = (rand() % 1000000) + 100000;  // 100,000 to 1,000,000
        cities[i].alienSightings = rand() % 100;  // 0 to 99 sightings
    }
}

void saveReportToFile(City cities[], int cityCount) {
    FILE *file = fopen("alien_invasion_report.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fprintf(file, "--- Alien Invasion Probability Report ---\n");
    for (int i = 0; i < cityCount; i++) {
        double probability = calculateProbability(cities[i]);
        fprintf(file, "City: %s | Population: %d | Alien Sightings: %d | Invasion Probability: %.2f%%\n",
                cities[i].name, cities[i].population, cities[i].alienSightings, probability * 100);
    }
    fclose(file);
    printf("Report saved to 'alien_invasion_report.txt'\n");
}

int main() {
    City cities[MAX_CITIES];
    int cityCount = 10;

    populateCities(cities, cityCount);
    displayReport(cities, cityCount);
    saveReportToFile(cities, cityCount);

    return 0;
}