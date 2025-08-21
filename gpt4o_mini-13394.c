//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_LIFE_FORMS 100
#define MAX_OBSERVATIONS 50

typedef struct {
    char name[50];
    int numberOfLifeForms;
    double distanceFromEarth; // in light-years
    double techLevel; // 0 to 1 scale
} Planet;

typedef struct {
    char name[50];
    int sightings;
} LifeForm;

typedef struct {
    double alienPresenceProbability;
    double invasionProbability;
} ProbabilityResult;

ProbabilityResult calculateProbabilities(Planet planet) {
    ProbabilityResult result;
    
    // Rough calculations based on distance, life forms, and technology level
    result.alienPresenceProbability = (double)planet.numberOfLifeForms / MAX_LIFE_FORMS * (1.0 - (planet.distanceFromEarth / 1000.0)) * planet.techLevel;

    // Some assumptions for invasion based on alien presence
    result.invasionProbability = result.alienPresenceProbability * 0.1; // 10% chance if aliens are present
    
    // Ensure probabilities are capped between 0 and 1
    if (result.alienPresenceProbability > 1.0) result.alienPresenceProbability = 1.0;
    if (result.invasionProbability > 1.0) result.invasionProbability = 1.0;
    
    return result;
}

void printProbabilities(Planet planet, ProbabilityResult result) {
    printf("----------------------------------------------------\n");
    printf("Planet Name: %s\n", planet.name);
    printf("Number of Life Forms: %d\n", planet.numberOfLifeForms);
    printf("Distance from Earth: %.2f light-years\n", planet.distanceFromEarth);
    printf("Tech Level: %.2f\n", planet.techLevel);
    
    printf("Alien Presence Probability: %.2f%%\n", result.alienPresenceProbability * 100);
    printf("Invasion Probability: %.2f%%\n", result.invasionProbability * 100);
    printf("----------------------------------------------------\n");
}

void populatePlanets(Planet planets[], int* planetCount) {
    srand(time(NULL));
    *planetCount = rand() % (MAX_PLANETS - 10) + 10; // Between 10 and MAX_PLANETS

    for (int i = 0; i < *planetCount; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].numberOfLifeForms = rand() % MAX_LIFE_FORMS;
        planets[i].distanceFromEarth = rand() % 1000; // Random distance from 0 to 999 light-years
        planets[i].techLevel = (double)(rand() % 100) / 100.0; // Between 0.0 and 1.0
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int planetCount;
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n\n");
    
    populatePlanets(planets, &planetCount);
    
    for (int i = 0; i < planetCount; i++) {
        ProbabilityResult result = calculateProbabilities(planets[i]);
        printProbabilities(planets[i], result);
    }

    printf("End of calculations.\n");
    return 0;
}