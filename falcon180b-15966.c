//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 100

typedef struct {
    int discovered;
    int has_technology;
    int is_hostile;
} Civilization;

Civilization civilizations[MAX_CIVILIZATIONS];
int num_civilizations;

void initialize_civilizations() {
    int i;
    for (i = 0; i < MAX_CIVILIZATIONS; i++) {
        civilizations[i].discovered = 0;
        civilizations[i].has_technology = 0;
        civilizations[i].is_hostile = 0;
    }
    num_civilizations = 0;
}

void discover_civilization(int index) {
    civilizations[index].discovered = 1;
}

void make_hostile(int index) {
    civilizations[index].is_hostile = 1;
}

int main() {
    srand(time(NULL));

    initialize_civilizations();

    int num_years_to_simulate = rand() % MAX_YEARS + 1;

    int i;
    for (i = 0; i < num_years_to_simulate; i++) {
        int num_civilizations_to_discover = rand() % MAX_CIVILIZATIONS + 1;

        int j;
        for (j = 0; j < num_civilizations_to_discover; j++) {
            int index = rand() % MAX_CIVILIZATIONS;
            while (index < num_civilizations) {
                index = rand() % MAX_CIVILIZATIONS;
            }
            discover_civilization(index);
            num_civilizations++;
        }

        int num_civilizations_to_make_hostile = rand() % num_civilizations + 1;

        j = 0;
        while (j < num_civilizations_to_make_hostile) {
            int index = rand() % num_civilizations;
            while (index < num_civilizations) {
                index = rand() % num_civilizations;
            }
            make_hostile(index);
            j++;
        }
    }

    int num_hostile_civilizations = 0;

    i = 0;
    while (i < num_civilizations) {
        if (civilizations[i].is_hostile) {
            num_hostile_civilizations++;
        }
        i++;
    }

    double probability_of_invasion = ((double) num_hostile_civilizations / num_civilizations) * 100.0;

    printf("After %d years of simulation, there is a %.2f%% probability of alien invasion.\n", num_years_to_simulate, probability_of_invasion);

    return 0;
}