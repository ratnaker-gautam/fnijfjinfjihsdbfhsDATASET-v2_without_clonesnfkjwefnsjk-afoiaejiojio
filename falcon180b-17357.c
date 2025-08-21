//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CIVILIZATIONS 1000
#define NUM_YEARS 100
#define PROBABILITY_OF_LIFE 0.1
#define PROBABILITY_OF_INTELLIGENCE 0.01
#define PROBABILITY_OF_COMMUNICATION 0.001
#define PROBABILITY_OF_INVASION 0.0001

int main() {
    srand(time(NULL));

    int numCivilizations = NUM_CIVILIZATIONS;
    int numYears = NUM_YEARS;
    double probabilityOfLife = PROBABILITY_OF_LIFE;
    double probabilityOfIntelligence = PROBABILITY_OF_INTELLIGENCE;
    double probabilityOfCommunication = PROBABILITY_OF_COMMUNICATION;
    double probabilityOfInvasion = PROBABILITY_OF_INVASION;

    int numCivilizationsWithLife = 0;
    int numCivilizationsWithIntelligence = 0;
    int numCivilizationsWithCommunication = 0;
    int numCivilizationsWithInvasion = 0;

    for (int i = 0; i < numCivilizations; i++) {
        if (rand() % 100 < probabilityOfLife) {
            numCivilizationsWithLife++;
        }

        if (rand() % 100 < probabilityOfIntelligence && numCivilizationsWithLife > 0) {
            numCivilizationsWithIntelligence++;
        }

        if (rand() % 100 < probabilityOfCommunication && numCivilizationsWithIntelligence > 0) {
            numCivilizationsWithCommunication++;
        }

        if (rand() % 100 < probabilityOfInvasion && numCivilizationsWithCommunication > 0) {
            numCivilizationsWithInvasion++;
        }
    }

    printf("Number of civilizations: %d\n", numCivilizations);
    printf("Number of civilizations with life: %d\n", numCivilizationsWithLife);
    printf("Number of civilizations with intelligence: %d\n", numCivilizationsWithIntelligence);
    printf("Number of civilizations with communication: %d\n", numCivilizationsWithCommunication);
    printf("Number of civilizations with invasion: %d\n", numCivilizationsWithInvasion);

    return 0;
}