//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CIVILIZATIONS 1000
#define MAX_NUM_PLANETS 10000

typedef struct {
    char name[50];
    int technology_level;
    int desire_for_conquest;
} Civilization;

typedef struct {
    char name[50];
    int population;
    int defense_level;
} Planet;

void generate_civilizations(Civilization civilizations[], int num_civilizations) {
    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].technology_level = rand() % 101;
        civilizations[i].desire_for_conquest = rand() % 101;
        sprintf(civilizations[i].name, "Civilization %d", i + 1);
    }
}

void generate_planets(Planet planets[], int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].population = rand() % 101;
        planets[i].defense_level = rand() % 101;
        sprintf(planets[i].name, "Planet %d", i + 1);
    }
}

int main() {
    srand(time(NULL));

    Civilization civilizations[MAX_NUM_CIVILIZATIONS];
    Planet planets[MAX_NUM_PLANETS];

    int num_civilizations = rand() % MAX_NUM_CIVILIZATIONS + 1;
    int num_planets = rand() % MAX_NUM_PLANETS + 1;

    generate_civilizations(civilizations, num_civilizations);
    generate_planets(planets, num_planets);

    int num_successful_invasions = 0;

    for (int i = 0; i < num_civilizations; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (civilizations[i].technology_level >= planets[j].defense_level && civilizations[i].desire_for_conquest > 50) {
                num_successful_invasions++;
            }
        }
    }

    double invasion_probability = (double) num_successful_invasions / (num_civilizations * num_planets) * 100;

    printf("Invasion probability: %.2f%%\n", invasion_probability);

    return 0;
}