//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SPACECRAFTS 100
#define MAX_ALIEN_TYPES 5
#define NUM_PLANETS 10

typedef struct {
    char name[20];
    int threatLevel;
    float occurrenceRate; // Probability of encountering this alien type
} Alien;

typedef struct {
    char name[20];
    int numSpacecrafts;
    Alien aliens[MAX_ALIEN_TYPES];
} Planet;

void initializeAliens(Alien aliens[]) {
    snprintf(aliens[0].name, sizeof(aliens[0].name), "Zorgons");
    aliens[0].threatLevel = 8;
    aliens[0].occurrenceRate = 0.75; // 75%

    snprintf(aliens[1].name, sizeof(aliens[1].name), "Blorgs");
    aliens[1].threatLevel = 5;
    aliens[1].occurrenceRate = 0.50; // 50%

    snprintf(aliens[2].name, sizeof(aliens[2].name), "Xenons");
    aliens[2].threatLevel = 9;
    aliens[2].occurrenceRate = 0.30; // 30%

    snprintf(aliens[3].name, sizeof(aliens[3].name), "Gorgons");
    aliens[3].threatLevel = 4;
    aliens[3].occurrenceRate = 0.60; // 60%

    snprintf(aliens[4].name, sizeof(aliens[4].name), "Blobians");
    aliens[4].threatLevel = 2;
    aliens[4].occurrenceRate = 0.20; // 20%
}

void initializePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].numSpacecrafts = rand() % (MAX_SPACECRAFTS + 1);
        for (int j = 0; j < MAX_ALIEN_TYPES; j++) {
            planets[i].aliens[j] = (Alien){0}; // Initialize aliens
        }
    }
}

void calculateInvasionProbability(Planet planets[], int numPlanets) {
    printf("\nInvasion Probability Report:\n");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < numPlanets; i++) {
        printf("On %s:\n", planets[i].name);
        for (int j = 0; j < MAX_ALIEN_TYPES; j++) {
            float probability = planets[i].numSpacecrafts * planets[i].aliens[j].occurrenceRate;
            printf("- Encountering %s with threat level %d: Probability = %.2f\n",
                   planets[i].aliens[j].name, planets[i].aliens[j].threatLevel, probability);
        }
        printf("--------------------------------------------------------------\n");
    }
}

void simulateInvasion(Planet planets[], int numPlanets) {
    printf("\nSimulating invasion scenarios...\n");
    for (int i = 0; i < numPlanets; i++) {
        for (int j = 0; j < MAX_ALIEN_TYPES; j++) {
            float chance = (float) rand() / RAND_MAX; // Random chance between 0.0 and 1.0
            if (chance < planets[i].aliens[j].occurrenceRate) {
                printf("Invasion occurred on %s by %s (Threat Level: %d)\n",
                       planets[i].name, planets[i].aliens[j].name, planets[i].aliens[j].threatLevel);
            } else {
                printf("No invasion on %s from %s\n", planets[i].name, planets[i].aliens[j].name);
            }
        }
    }
}

void displayAlienTypes(Alien aliens[]) {
    printf("\nAvailable Alien Types:\n");
    for (int i = 0; i < MAX_ALIEN_TYPES; i++) {
        printf("%d. %s (Threat Level: %d, Occurrence Rate: %.2f)\n",
               i + 1, aliens[i].name, aliens[i].threatLevel, aliens[i].occurrenceRate);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    Planet planets[NUM_PLANETS];
    Alien aliens[MAX_ALIEN_TYPES];

    initializeAliens(aliens);
    initializePlanets(planets);

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < MAX_ALIEN_TYPES; j++) {
            planets[i].aliens[j] = aliens[j];
        }
    }

    displayAlienTypes(aliens);
    calculateInvasionProbability(planets, NUM_PLANETS);
    simulateInvasion(planets, NUM_PLANETS);

    return 0;
}