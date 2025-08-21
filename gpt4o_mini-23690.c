//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HYPOTHETICAL_SIGHTINGS 100
#define MAX_STARS_IN_GALAXY 1000000000
#define ALIEN_INTELLIGENCE_LEVEL 5.0

typedef struct {
    int sightingId;
    float probability;
    char *location;
} Sighting;

void generateSighting(Sighting *sighting, int id) {
    sighting->sightingId = id;
    sighting->probability = ((float)rand() / (float)(RAND_MAX)) * ALIEN_INTELLIGENCE_LEVEL;
    
    if (rand() % 2 == 0) {
        sighting->location = "Mars";
    } else {
        sighting->location = "Venus";
    }
}

void simulateAlienInvasion(Sighting *sightings, int numSightings) {
    printf("======= 🌌 Alien Invasion Simulation 🌌 =======\n");
    for (int i = 0; i < numSightings; i++) {
        printf("Sighting ID: %d | Location: %s | Invasion Probability: %.2f%%\n",
               sightings[i].sightingId,
               sightings[i].location,
               sightings[i].probability * 100);
    }
}

float calculateTotalProbability(Sighting *sightings, int numSightings) {
    float total = 0.0;
    for (int i = 0; i < numSightings; i++) {
        total += sightings[i].probability;
    }
    return total / numSightings;
}

int main() {
    srand(time(NULL));
    
    Sighting sightings[MAX_HYPOTHETICAL_SIGHTINGS];
    int numSightings = rand() % MAX_HYPOTHETICAL_SIGHTINGS + 1;  // Randomize number of sightings 

    for (int i = 0; i < numSightings; i++) {
        generateSighting(&sightings[i], i + 1);
    }

    simulateAlienInvasion(sightings, numSightings);
    
    float averageProbability = calculateTotalProbability(sightings, numSightings);
    
    printf("======= 🌌 Final Summary of Alien Invasion 🌌 =======\n");
    printf("Total Sightings: %d\n", numSightings);
    printf("Average Invasion Probability: %.2f%%\n", averageProbability * 100);
    printf("May the stars shine brightly and may we be ever curious! 🌠\n\n");

    return 0;
}