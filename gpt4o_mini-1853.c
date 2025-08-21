//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIEN_RACES 5

typedef struct {
    char name[20];
    float invasionProbability; // Probability on a scale from 0 to 1
} AlienRace;

typedef struct {
    char name[20];
    float distance; // Distance from Earth in light years
    float resources; // Resource richness on a scale from 0 to 1
    AlienRace alienRaces[MAX_ALIEN_RACES];
    int raceCount;
} Planet;

void initializeAlienRaces(AlienRace races[]) {
    // Initialize alien races with probabilities
    snprintf(races[0].name, sizeof(races[0].name), "Zorgonian");
    races[0].invasionProbability = 0.8;
    
    snprintf(races[1].name, sizeof(races[1].name), "Trevaxian");
    races[1].invasionProbability = 0.5;

    snprintf(races[2].name, sizeof(races[2].name), "Xentarian");
    races[2].invasionProbability = 0.7;

    snprintf(races[3].name, sizeof(races[3].name), "Bliptronian");
    races[3].invasionProbability = 0.3;
    
    snprintf(races[4].name, sizeof(races[4].name), "Qualthor");
    races[4].invasionProbability = 0.9;
}

void initializePlanets(Planet planets[], AlienRace races[], int planetCount) {
    for (int i = 0; i < planetCount; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].distance = (rand() % 100) + 1; // distance between 1 and 100 light years
        planets[i].resources = (rand() % 100) / 100.0; // resource richness between 0.0 and 1.0
        planets[i].raceCount = rand() % (MAX_ALIEN_RACES + 1); // random number of races

        for (int j = 0; j < planets[i].raceCount; j++) {
            planets[i].alienRaces[j] = races[rand() % MAX_ALIEN_RACES];
        }
    }
}

void calculateInvasionProbabilities(Planet planets[], int planetCount) {
    printf("\nInvasion Probabilities for Each Planet:\n");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < planetCount; i++) {
        float totalProbability = 0.0;
        for (int j = 0; j < planets[i].raceCount; j++) {
            totalProbability += planets[i].alienRaces[j].invasionProbability;
        }
        float averageProbability = planets[i].raceCount > 0 ? totalProbability / planets[i].raceCount : 0;
        printf("Planet: %s, Distance: %.2f light years, Resources: %.2f, Avg Invasion Probability: %.2f\n",
               planets[i].name, planets[i].distance, planets[i].resources, averageProbability);
    }
}

void displayAlienRaces(AlienRace races[]) {
    printf("\nList of Alien Races:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < MAX_ALIEN_RACES; i++) {
        printf("Race: %s, Invasion Probability: %.2f\n",
               races[i].name, races[i].invasionProbability);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    AlienRace alienRaces[MAX_ALIEN_RACES];
    Planet planets[MAX_PLANETS];
    
    initializeAlienRaces(alienRaces);
    initializePlanets(planets, alienRaces, MAX_PLANETS);
    calculateInvasionProbabilities(planets, MAX_PLANETS);
    displayAlienRaces(alienRaces);
    
    return 0;
}