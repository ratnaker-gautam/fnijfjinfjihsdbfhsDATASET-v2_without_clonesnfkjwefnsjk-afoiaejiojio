//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 100
#define MAX_ALIENS 100
#define MAX_YEARS 1000
#define THRESHOLD 0.5 // Probability threshold for invasion

struct planet {
    char name[20];
    int population;
    int technology;
    int resources;
    int defense;
};

struct alien {
    char name[20];
    int population;
    int technology;
    int resources;
    int defense;
};

int main() {
    srand(time(NULL));

    // Initialize planets
    struct planet planets[MAX_PLANETS];
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].population = rand() % 100000 + 1;
        planets[i].technology = rand() % 100 + 1;
        planets[i].resources = rand() % 100 + 1;
        planets[i].defense = rand() % 100 + 1;
        sprintf(planets[i].name, "Planet %d", i + 1);
    }

    // Initialize aliens
    struct alien aliens[MAX_ALIENS];
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].population = rand() % 1000000 + 1;
        aliens[i].technology = rand() % 1000 + 1;
        aliens[i].resources = rand() % 1000 + 1;
        aliens[i].defense = rand() % 1000 + 1;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }

    // Run simulation for MAX_YEARS years
    int years = 0;
    while (years < MAX_YEARS) {
        // Check for alien invasions
        for (int i = 0; i < MAX_ALIENS; i++) {
            for (int j = 0; j < MAX_PLANETS; j++) {
                if (aliens[i].population > planets[j].population &&
                    aliens[i].technology > planets[j].technology &&
                    aliens[i].resources > planets[j].resources &&
                    aliens[i].defense > planets[j].defense) {
                    printf("Invasion on Planet %s by Alien %s in year %d\n",
                            planets[j].name, aliens[i].name, years + 1);
                    return 0;
                }
            }
        }

        // Advance time
        years++;
    }

    printf("No invasion occurred in %d years.\n", MAX_YEARS);

    return 0;
}