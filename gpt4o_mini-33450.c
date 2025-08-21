//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CITIES 100
#define ALIEN_GENERATION_CHANCE 0.2
#define MAX_TIME_UNTIL_INVASION 10  // years

typedef struct {
    char name[30];
    int population;
    int alienPopulation;
    double invasionProbability;
} City;

void initializeCities(City cities[], int cityCount) {
    for (int i = 0; i < cityCount; i++) {
        sprintf(cities[i].name, "City_%d", i + 1);
        cities[i].population = rand() % 1000000 + 100000; // Random population between 100k and 1m
        cities[i].alienPopulation = 0;
        cities[i].invasionProbability = 0.0;
    }
}

double calculateAlienInvasionProbability(int population, int alienPopulation) {
    if (population <= 0) return 0.0;
    double ratio = (double)alienPopulation / population;
    double probability = ratio * 100; // Convert to percentage
    return probability > 100 ? 100 : probability;
}

void generateAliens(City *city) {
    if (((double)rand() / RAND_MAX) < ALIEN_GENERATION_CHANCE) {
        int newAliens = rand() % (city->population / 10); // New aliens can be up to 10% of population
        city->alienPopulation += newAliens;
    }
}

void updateInvasionProbabilities(City cities[], int cityCount) {
    for (int i = 0; i < cityCount; i++) {
        cities[i].invasionProbability = calculateAlienInvasionProbability(cities[i].population, cities[i].alienPopulation);
    }
}

void simulateTimeStep(City cities[], int cityCount) {
    for (int i = 0; i < cityCount; i++) {
        generateAliens(&cities[i]);
    }
    updateInvasionProbabilities(cities, cityCount);
}

void printCityInfo(City cities[], int cityCount) {
    printf("City Info:\n");
    for (int i = 0; i < cityCount; i++) {
        printf("Name: %s, Population: %d, Alien Population: %d, Invasion Probability: %.2f%%\n",
               cities[i].name, cities[i].population, cities[i].alienPopulation, cities[i].invasionProbability);
    }
}

void runSimulation(int years, int cityCount) {
    City cities[MAX_CITIES];
    initializeCities(cities, cityCount);

    for (int year = 0; year < years; year++) {
        printf("\nYear %d:\n", year + 1);
        simulateTimeStep(cities, cityCount);
        printCityInfo(cities, cityCount);
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    int cityCount = 5;  // Number of cities to simulate
    int simulationYears = rand() % MAX_TIME_UNTIL_INVASION + 1; // Randomize years between 1 and MAX_TIME_UNTIL_INVASION

    runSimulation(simulationYears, cityCount);
    return 0;
}