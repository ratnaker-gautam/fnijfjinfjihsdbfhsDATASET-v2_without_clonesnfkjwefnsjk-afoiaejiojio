//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_RESOURCES 100
#define MAX_TECHNOLOGIES 5

typedef struct {
    char name[50];
    int resources;
    int technologyLevel;
} Planet;

typedef struct {
    char name[50];
    int probability;
} AlienRace;

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Zoglar", "Terra Nova", "Galtor", "Xenon Prime", "Seris", 
                                  "Aquaflorex", "Blorath", "Tantra", "Mircon", "Elysium"};

    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planetNames[i]);
        planets[i].resources = rand() % MAX_RESOURCES + 1;
        planets[i].technologyLevel = rand() % MAX_TECHNOLOGIES + 1;
    }
}

void initializeAlienRaces(AlienRace alienRaces[], int count) {
    const char *raceNames[] = {"Insectoids", "Reptilians", "Grey Aliens", "Nordics", "Anunnaki"};

    for (int i = 0; i < count; i++) {
        snprintf(alienRaces[i].name, sizeof(alienRaces[i].name), "%s", raceNames[i]);
        alienRaces[i].probability = (rand() % 100) + 1; // Probability from 1 to 100
    }
}

float calculateInvasionProbability(Planet planet, AlienRace alien) {
    float baseProbability = (float)planet.resources * alien.probability / 100.0f;
    float techFactor = (float)planet.technologyLevel / MAX_TECHNOLOGIES;
    
    // The probability is inversely affected by technology level
    return baseProbability * (1 - techFactor);
}

void displayInvasionProbabilities(Planet planets[], AlienRace alienRaces[], int planetCount, int alienCount) {
    printf("Invasion Probabilities:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < planetCount; i++) {
        for (int j = 0; j < alienCount; j++) {
            float probability = calculateInvasionProbability(planets[i], alienRaces[j]);
            printf("Planet: %-15s | Alien Race: %-15s | Probability: %.2f%%\n", 
                   planets[i].name, alienRaces[j].name, probability);
        }
    }
    printf("---------------------------------------------------\n");
}

void runInvasionSimulation() {
    srand(time(NULL));  // Seed for randomness

    Planet planets[MAX_PLANETS];
    AlienRace alienRaces[MAX_TECHNOLOGIES];

    // Initialize planets and alien races
    initializePlanets(planets, MAX_PLANETS);
    initializeAlienRaces(alienRaces, MAX_TECHNOLOGIES);

    // Display invasion probabilities
    displayInvasionProbabilities(planets, alienRaces, MAX_PLANETS, MAX_TECHNOLOGIES);
}

int main() {
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("===========================================\n");

    runInvasionSimulation();

    printf("Thank you for using the calculator. May the odds be ever in your favor!\n");
    return 0;
}