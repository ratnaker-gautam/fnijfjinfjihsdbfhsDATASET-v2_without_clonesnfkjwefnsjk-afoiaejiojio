//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CIVILIZATIONS 1000
#define NUM_YEARS 100

struct Civilization {
    int intelligence;
    int technology;
    int aggression;
    int population;
    int planet;
};

void initializeCivilizations(struct Civilization civilizations[NUM_CIVILIZATIONS]) {
    for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
        civilizations[i].intelligence = rand() % 101;
        civilizations[i].technology = rand() % 101;
        civilizations[i].aggression = rand() % 101;
        civilizations[i].population = rand() % 101;
        civilizations[i].planet = rand() % 101;
    }
}

int calculateInvasionProbability(struct Civilization invader, struct Civilization defender) {
    int probability = 0;
    probability += invader.intelligence;
    probability += invader.technology;
    probability += invader.aggression;
    probability -= defender.intelligence;
    probability -= defender.technology;
    probability -= defender.aggression;
    probability += rand() % 101;
    return probability;
}

int main() {
    srand(time(NULL));
    struct Civilization civilizations[NUM_CIVILIZATIONS];
    initializeCivilizations(civilizations);

    for (int year = 0; year < NUM_YEARS; year++) {
        for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
            for (int j = i + 1; j < NUM_CIVILIZATIONS; j++) {
                int invasionProbability = calculateInvasionProbability(civilizations[i], civilizations[j]);
                if (invasionProbability > 0) {
                    printf("Civilization %d invades civilization %d in year %d\n", i, j, year);
                }
            }
        }
    }

    return 0;
}