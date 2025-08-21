//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CIVILIZATIONS 100
#define MAX_NUM_PLANETS 1000
#define MAX_NUM_YEARS 1000000

typedef struct {
    char name[50];
    int technology_level;
    int hostility;
    int population_size;
} Civilization;

typedef struct {
    int distance_from_earth;
    int number_of_civilizations;
    Civilization civilizations[MAX_NUM_CIVILIZATIONS];
} Planet;

void generate_random_civilization(Civilization* civ) {
    civ->technology_level = rand() % 10 + 1;
    civ->hostility = rand() % 10 + 1;
    civ->population_size = rand() % 1000000 + 10000;
    sprintf(civ->name, "Civilization %d", rand() % 1000000);
}

void generate_random_planet(Planet* planet) {
    planet->distance_from_earth = rand() % 100000 + 1;
    planet->number_of_civilizations = rand() % 10 + 1;

    for (int i = 0; i < planet->number_of_civilizations; i++) {
        generate_random_civilization(&planet->civilizations[i]);
    }
}

void simulate_invasion(Planet* planet, int num_years) {
    int num_invasions = 0;

    for (int i = 0; i < planet->number_of_civilizations; i++) {
        Civilization* attacker = &planet->civilizations[i];
        Civilization* defender = &planet->civilizations[(i + 1) % planet->number_of_civilizations];

        if (attacker->hostility > defender->hostility) {
            num_invasions++;
        }
    }

    double invasion_probability = ((double) num_invasions / planet->number_of_civilizations) * 100;
    printf("Invasion probability after %d years: %.2f%%\n", num_years, invasion_probability);
}

int main() {
    srand(time(NULL));

    Planet earth;
    generate_random_planet(&earth);

    int num_years = 0;
    while (num_years < MAX_NUM_YEARS) {
        simulate_invasion(&earth, num_years);
        num_years += 10;
    }

    return 0;
}