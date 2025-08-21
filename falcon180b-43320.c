//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_PLANETS 1000
#define MAX_YEARS 1000

typedef struct {
    int num_planets;
    int technology_level;
} Civilization;

typedef struct {
    int num_civilizations;
    Civilization civilizations[MAX_CIVILIZATIONS];
} Universe;

void initialize_universe(Universe *universe) {
    int i;

    for (i = 0; i < MAX_CIVILIZATIONS; i++) {
        universe->civilizations[i].num_planets = rand() % MAX_PLANETS + 1;
        universe->civilizations[i].technology_level = rand() % 10 + 1;
    }

    universe->num_civilizations = MAX_CIVILIZATIONS;
}

void print_civilization(Civilization civilization) {
    printf("Civilization: %d planets, technology level %d\n", civilization.num_planets, civilization.technology_level);
}

void print_universe(Universe universe) {
    int i;

    for (i = 0; i < universe.num_civilizations; i++) {
        print_civilization(universe.civilizations[i]);
    }
}

int main() {
    Universe universe;
    int i, j, k;

    srand(time(NULL));
    initialize_universe(&universe);

    for (i = 0; i < MAX_YEARS; i++) {
        for (j = 0; j < universe.num_civilizations; j++) {
            for (k = 0; k < universe.civilizations[j].num_planets; k++) {
                // Simulate a year of technological advancement
                universe.civilizations[j].technology_level++;
            }
        }

        // Check for invasions
        for (j = 0; j < universe.num_civilizations; j++) {
            for (k = 0; k < universe.civilizations[j].num_planets; k++) {
                if (rand() % universe.civilizations[j].technology_level == 0) {
                    // Invasion successful
                    printf("Civilization %d has invaded planet %d!\n", j, k);
                }
            }
        }
    }

    return 0;
}