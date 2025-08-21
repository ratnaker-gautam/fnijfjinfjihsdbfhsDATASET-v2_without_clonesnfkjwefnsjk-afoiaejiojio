//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 1000
#define MAX_INVASIONS 1000

typedef struct {
    char name[50];
    int population;
    int defense_level;
} Planet;

typedef struct {
    char name[50];
    int population;
    int technology_level;
} Alien;

void generate_planets(Planet planets[], int num_planets) {
    srand(time(NULL));
    for (int i = 0; i < num_planets; i++) {
        planets[i].population = rand() % 1000000;
        planets[i].defense_level = rand() % 100;
        sprintf(planets[i].name, "Planet %d", i + 1);
    }
}

void generate_aliens(Alien aliens[], int num_aliens) {
    srand(time(NULL));
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].population = rand() % 1000000;
        aliens[i].technology_level = rand() % 100;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }
}

int calculate_invasion_probability(Planet planet, Alien alien) {
    int defense = planet.defense_level;
    int technology = alien.technology_level;
    int population_diff = alien.population - planet.population;

    if (defense >= technology) {
        return 0;
    } else if (defense < technology && population_diff > 0) {
        return ((defense * 100) / technology) * population_diff;
    } else {
        return -1;
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Alien aliens[MAX_INVASIONS];

    int num_planets = rand() % MAX_PLANETS + 1;
    int num_aliens = rand() % MAX_INVASIONS + 1;

    generate_planets(planets, num_planets);
    generate_aliens(aliens, num_aliens);

    for (int i = 0; i < num_aliens; i++) {
        for (int j = 0; j < num_planets; j++) {
            int probability = calculate_invasion_probability(planets[j], aliens[i]);
            if (probability!= -1) {
                printf("The %s have a %d%% chance of invading %s.\n", aliens[i].name, probability, planets[j].name);
            }
        }
    }

    return 0;
}