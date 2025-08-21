//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 100
#define MAX_CIVILIZATIONS 100
#define MAX_PLANETS 1000
#define MAX_YEARS 1000000

struct Civilization {
    char name[100];
    int technology_level;
    int aggression;
    int population;
    int planet_count;
};

struct Planet {
    char name[100];
    int habitability;
    int population;
    int resources;
};

int main(void) {
    srand(time(NULL));

    int num_civilizations = rand() % MAX_CIVILIZATIONS + 1;
    int num_planets = rand() % MAX_PLANETS + 1;

    struct Civilization civilizations[num_civilizations];
    struct Planet planets[num_planets];

    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].technology_level = rand() % 100;
        civilizations[i].aggression = rand() % 100;
        civilizations[i].population = rand() % 1000000;
        civilizations[i].planet_count = rand() % num_planets + 1;
    }

    for (int i = 0; i < num_planets; i++) {
        planets[i].habitability = rand() % 100;
        planets[i].population = rand() % 1000000;
        planets[i].resources = rand() % 100;
    }

    int num_years = 0;
    int num_invasions = 0;

    while (num_invasions < MAX_TRIES && num_years < MAX_YEARS) {
        num_years++;

        for (int i = 0; i < num_civilizations; i++) {
            for (int j = 0; j < civilizations[i].planet_count; j++) {
                int target_planet = rand() % num_planets;

                if (target_planet!= i) {
                    if (civilizations[i].technology_level >= civilizations[target_planet].technology_level &&
                        civilizations[i].aggression >= 50) {
                        if (planets[target_planet].habitability >= 50) {
                            if (planets[target_planet].population > 0) {
                                num_invasions++;
                                printf("Invasion of %s by %s in year %d\n", planets[target_planet].name, civilizations[i].name, num_years);
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Total invasions: %d\n", num_invasions);

    return 0;
}