//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_CIVILIZATIONS 1000
#define MAX_YEARS 100
#define PROBABILITY_THRESHOLD 0.5

typedef struct {
    char name[32];
    int year_founded;
    int technology_level;
} Civilization;

void generate_civilizations(Civilization civilizations[], int num_civilizations) {
    srand(time(NULL));

    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].year_founded = rand() % MAX_YEARS + 1;
        civilizations[i].technology_level = rand() % 100;
        sprintf(civilizations[i].name, "Civilization %d", i + 1);
    }
}

int main() {
    Civilization civilizations[MAX_CIVILIZATIONS];
    int num_civilizations = rand() % MAX_CIVILIZATIONS + 1;
    generate_civilizations(civilizations, num_civilizations);

    printf("Alien Invasion Probability Calculator\n");
    printf("Number of civilizations: %d\n", num_civilizations);

    for (int year = 1; year <= MAX_YEARS; year++) {
        int num_advanced_civilizations = 0;

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].technology_level >= (year * 10)) {
                num_advanced_civilizations++;
            }
        }

        double probability = (double)num_advanced_civilizations / num_civilizations;

        if (probability >= PROBABILITY_THRESHOLD) {
            printf("Year %d - Invasion probability: %.2f%%\n", year, probability * 100);
        }
    }

    return 0;
}