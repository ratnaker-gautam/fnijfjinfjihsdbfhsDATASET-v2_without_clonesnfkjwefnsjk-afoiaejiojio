//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 1000

typedef struct {
    int exists;
    int technology_level;
    int hostility;
} Civilization;

Civilization civilizations[MAX_CIVILIZATIONS];
int num_civilizations;

void init_civilizations() {
    for (int i = 0; i < MAX_CIVILIZATIONS; i++) {
        civilizations[i].exists = 0;
        civilizations[i].technology_level = 0;
        civilizations[i].hostility = 0;
    }
    num_civilizations = 0;
}

void create_civilization() {
    int exists = rand() % 2;
    int technology_level = rand() % 10;
    int hostility = rand() % 3;

    Civilization new_civilization = {exists, technology_level, hostility};
    civilizations[num_civilizations] = new_civilization;
    num_civilizations++;
}

int main() {
    srand(time(NULL));
    init_civilizations();

    for (int i = 0; i < 50; i++) {
        create_civilization();
    }

    int year = 0;
    int invasions = 0;

    while (year < MAX_YEARS && invasions < 10) {
        year++;

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].exists && civilizations[i].hostility > 0) {
                int invasion_chance = rand() % 100;
                if (invasion_chance < civilizations[i].hostility) {
                    invasions++;
                    printf("Civilization %d has invaded in year %d!\n", i, year);
                }
            }
        }
    }

    printf("The Earth has been invaded %d times in the past %d years.\n", invasions, year);

    return 0;
}