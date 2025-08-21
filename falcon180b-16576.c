//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CIVILIZATIONS 1000
#define NUM_YEARS 100

struct Civilization {
    int discovered_space_travel;
    int level_of_technology;
    int aggressiveness;
};

void initialize_civilizations(struct Civilization civilizations[NUM_CIVILIZATIONS]) {
    for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
        civilizations[i].discovered_space_travel = rand() % 2;
        civilizations[i].level_of_technology = rand() % 10;
        civilizations[i].aggressiveness = rand() % 10;
    }
}

int main() {
    srand(time(NULL));

    struct Civilization civilizations[NUM_CIVILIZATIONS];
    initialize_civilizations(civilizations);

    int num_invading_civilizations = 0;

    for (int year = 0; year < NUM_YEARS; year++) {
        printf("Year %d:\n", year);

        for (int i = 0; i < NUM_CIVILIZATIONS; i++) {
            if (civilizations[i].discovered_space_travel && civilizations[i].level_of_technology >= 8 && civilizations[i].aggressiveness >= 7) {
                num_invading_civilizations++;
            }
        }

        if (num_invading_civilizations > 0) {
            printf("Invasion detected!\n");
            break;
        }
    }

    if (num_invading_civilizations == 0) {
        printf("No invasion detected in %d years.\n", NUM_YEARS);
    }

    return 0;
}