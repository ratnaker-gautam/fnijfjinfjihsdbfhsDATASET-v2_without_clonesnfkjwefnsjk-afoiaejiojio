//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 100
#define NUM_PLANETS 10

typedef struct {
    char name[20];
    int population;
    int technology_level;
} Planet;

void initialize_planets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].population = rand() % 1000000;
        planets[i].technology_level = rand() % 100;
    }
}

void print_planet(Planet planet) {
    printf("Name: %s\n", planet.name);
    printf("Population: %d\n", planet.population);
    printf("Technology Level: %d\n", planet.technology_level);
}

int main() {
    srand(time(0));

    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    int num_invaded_planets = 0;
    for (int i = 0; i < NUM_ALIENS; i++) {
        printf("Alien %d is invading...\n", i + 1);
        int target_planet = rand() % NUM_PLANETS;
        printf("Target planet: %s\n", planets[target_planet].name);

        if (planets[target_planet].technology_level >= 50) {
            printf("The aliens were repelled by the advanced technology on Planet %s.\n", planets[target_planet].name);
        } else {
            printf("Planet %s has been invaded by the aliens!\n", planets[target_planet].name);
            num_invaded_planets++;
        }
    }

    printf("Out of %d planets, %d have been invaded by the aliens.\n", NUM_PLANETS, num_invaded_planets);

    return 0;
}