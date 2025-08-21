//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_GALAXIES 100
#define MAX_PLANETS 200
#define MAX_SPECIES 10
#define MAX_ATTEMPTS 10000

typedef struct {
    char name[50];
    double invasionProbability; 
} AlienSpecies;

typedef struct {
    char name[50];
    int distanceFromEarth; 
    AlienSpecies species[MAX_SPECIES];
    int speciesCount;
} Planet;

typedef struct {
    char name[50];
    Planet planets[MAX_PLANETS];
    int planetCount;
} Galaxy;

Galaxy galaxies[MAX_GALAXIES];
int galaxyCount = 0;

int generateRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

double calculateInvasionProbability(int distance, int speciesCount) {
    double probability = (double)speciesCount / distance;
    return probability > 1.0 ? 1.0 : probability;
}

void initializeAliens() {
    for (int g = 0; g < galaxyCount; g++) {
        Galaxy* galaxy = &galaxies[g];
        for (int p = 0; p < galaxy->planetCount; p++) {
            Planet* planet = &galaxy->planets[p];
            for (int s = 0; s < planet->speciesCount; s++) {
                AlienSpecies* species = &planet->species[s];
                species->invasionProbability = calculateInvasionProbability(planet->distanceFromEarth, planet->speciesCount);
            }
        }
    }
}

void displayInvasionProbabilities() {
    for (int g = 0; g < galaxyCount; g++) {
        Galaxy* galaxy = &galaxies[g];
        printf("Galaxy: %s\n", galaxy->name);
        for (int p = 0; p < galaxy->planetCount; p++) {
            Planet* planet = &galaxy->planets[p];
            printf("  Planet: %s (Distance from Earth: %d light years)\n", planet->name, planet->distanceFromEarth);
            for (int s = 0; s < planet->speciesCount; s++) {
                AlienSpecies* species = &planet->species[s];
                printf("    Species: %s, Invasion Probability: %.2f%%\n", species->name, species->invasionProbability * 100);
            }
        }
    }
}

void addGalaxy(const char* galaxyName, int planetCount) {
    if (galaxyCount < MAX_GALAXIES) {
        Galaxy* galaxy = &galaxies[galaxyCount++];
        snprintf(galaxy->name, sizeof(galaxy->name), "%s", galaxyName);
        galaxy->planetCount = planetCount;
        for (int i = 0; i < planetCount; i++) {
            Planet* planet = &galaxy->planets[i];
            snprintf(planet->name, sizeof(planet->name), "Planet_%d", i + 1);
            planet->distanceFromEarth = generateRandomNumber(1, 10000);
            planet->speciesCount = generateRandomNumber(1, MAX_SPECIES);
            for (int j = 0; j < planet->speciesCount; j++) {
                snprintf(planet->species[j].name, sizeof(planet->species[j].name), "Species_%d_%d", i + 1, j + 1);
            }
        }
    } else {
        printf("Cannot add more galaxies. Maximum limit reached.\n");
    }
}

int main() {
    srand(time(NULL));

    // Create galaxies and planets
    addGalaxy("Milky Way", generateRandomNumber(1, MAX_PLANETS));
    addGalaxy("Andromeda", generateRandomNumber(1, MAX_PLANETS));
    addGalaxy("Triangulum", generateRandomNumber(1, MAX_PLANETS));

    // Initialize alien invasion probabilities
    initializeAliens();

    // Display the invasion probabilities
    displayInvasionProbabilities();

    return 0;
}