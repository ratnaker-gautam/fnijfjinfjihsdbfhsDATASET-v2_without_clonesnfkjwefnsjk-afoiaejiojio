//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define INIT_POPULATION 1000
#define INIT_RESOURCES 5000
#define INIT_TECHNOLOGY 1
#define INIT_DEFENSE 1
#define ALIEN_INVASION_CHANCE 0.01
#define RESOURCE_DEPLETION_RATE 0.01
#define POPULATION_GROWTH_RATE 0.01
#define TECHNOLOGY_ADVANCEMENT_RATE 0.01
#define DEFENSE_STRENGTHENING_RATE 0.01
#define MAX_YEARS 50

struct planet {
    int population;
    int resources;
    int technology;
    int defense;
};

void initialize_planet(struct planet *planet) {
    planet->population = INIT_POPULATION;
    planet->resources = INIT_RESOURCES;
    planet->technology = INIT_TECHNOLOGY;
    planet->defense = INIT_DEFENSE;
}

void simulate_year(struct planet *planet) {
    // Resource depletion
    planet->resources -= planet->resources * RESOURCE_DEPLETION_RATE;

    // Population growth
    planet->population += planet->population * POPULATION_GROWTH_RATE;

    // Technology advancement
    if (rand() % 100 < TECHNOLOGY_ADVANCEMENT_RATE * 100) {
        planet->technology++;
    }

    // Defense strengthening
    if (rand() % 100 < DEFENSE_STRENGTHENING_RATE * 100) {
        planet->defense++;
    }
}

int main() {
    srand(time(NULL));

    struct planet earth;
    initialize_planet(&earth);

    int years = 0;
    while (years < MAX_YEARS) {
        simulate_year(&earth);
        years++;

        if (earth.population == 0 || earth.resources == 0) {
            printf("Humanity has been wiped out in year %d.\n", years);
            break;
        }

        if (rand() % 100 < ALIEN_INVASION_CHANCE) {
            int alien_attack_strength = rand() % 100 + 1;
            int earth_defense_strength = earth.defense * 10;

            if (alien_attack_strength > earth_defense_strength) {
                printf("The Earth has been invaded by aliens in year %d.\n", years);
                break;
            }
        }
    }

    return 0;
}