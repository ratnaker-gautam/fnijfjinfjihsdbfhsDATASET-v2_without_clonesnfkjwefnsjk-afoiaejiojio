//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_OF_CIVILIZATIONS 100
#define MAX_NUM_OF_PLANETS 1000
#define MAX_NUM_OF_YEARS 10000

struct Civilization {
    int num_of_planets;
    int technology_level;
    int hostility;
};

struct Planet {
    int inhabited;
    int technology_level;
    int defense_level;
};

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize civilizations
    struct Civilization civilizations[MAX_NUM_OF_CIVILIZATIONS];
    int num_of_civilizations = 0;

    // Initialize planets
    struct Planet planets[MAX_NUM_OF_PLANETS];
    int num_of_planets = 0;

    // Initialize simulation
    int year = 0;

    // Loop until end of simulation
    while (year < MAX_NUM_OF_YEARS) {
        // Print current year
        printf("Year %d\n", year);

        // Advance technology levels
        for (int i = 0; i < num_of_civilizations; i++) {
            civilizations[i].technology_level++;
        }
        for (int i = 0; i < num_of_planets; i++) {
            planets[i].technology_level++;
        }

        // Check for alien invasions
        for (int i = 0; i < num_of_civilizations; i++) {
            for (int j = 0; j < num_of_planets; j++) {
                if (planets[j].inhabited && civilizations[i].technology_level > planets[j].defense_level) {
                    printf("Alien invasion on planet %d by civilization %d\n", j, i);
                    planets[j].inhabited = 0;
                }
            }
        }

        // Print current state of civilizations and planets
        for (int i = 0; i < num_of_civilizations; i++) {
            printf("Civilization %d has %d planets, technology level %d, and hostility %d\n", i, civilizations[i].num_of_planets, civilizations[i].technology_level, civilizations[i].hostility);
        }
        for (int i = 0; i < num_of_planets; i++) {
            if (planets[i].inhabited) {
                printf("Planet %d is inhabited, has technology level %d, and defense level %d\n", i, planets[i].technology_level, planets[i].defense_level);
            }
        }

        // Advance year
        year++;
    }

    return 0;
}