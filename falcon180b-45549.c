//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_CIVILIZATIONS 1000
#define YEAR_ZERO 2022
#define MAX_YEARS 500

struct Civilization {
    int exists;
    int technology_level;
    int aggression_level;
    int likelihood_to_invade;
};

int main() {
    srand(time(NULL));
    struct Civilization civilizations[NUM_CIVILIZATIONS];

    for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
        civilizations[i].exists = 0;
        civilizations[i].technology_level = rand() % 10;
        civilizations[i].aggression_level = rand() % 10;
        civilizations[i].likelihood_to_invade = rand() % 100;
    }

    int num_civilizations_existing = 0;
    int num_invasions = 0;

    for (int year = YEAR_ZERO; year < MAX_YEARS; year++) {
        for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
            if (civilizations[i].exists) {
                if (civilizations[i].likelihood_to_invade <= civilizations[i].aggression_level) {
                    num_invasions++;
                }
            }
        }

        for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
            if (civilizations[i].exists) {
                int chance_of_extinction = rand() % 100;

                if (chance_of_extinction <= (10 - civilizations[i].technology_level)) {
                    civilizations[i].exists = 0;
                    num_civilizations_existing--;
                }
            }
        }

        if (num_civilizations_existing == 0) {
            break;
        }
    }

    double probability_of_invasion = ((double) num_invasions / (double) MAX_YEARS) * 100;

    printf("Over the course of %d years, there is a %.2f%% chance of an alien invasion.\n", MAX_YEARS, probability_of_invasion);

    return 0;
}