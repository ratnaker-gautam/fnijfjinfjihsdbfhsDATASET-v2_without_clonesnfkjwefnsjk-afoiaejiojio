//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 1000
#define MAX_INVASIONS 100

typedef struct {
    float distance_from_earth;
    int population;
    int technology_level;
} Planet;

Planet planets[MAX_PLANETS];
int num_planets = 0;

void generate_planets() {
    srand(time(0));
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].distance_from_earth = rand() % 1000000;
        planets[i].population = rand() % 1000000;
        planets[i].technology_level = rand() % 100;
    }
}

void sort_planets_by_distance() {
    for (int i = 0; i < num_planets - 1; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            if (planets[i].distance_from_earth > planets[j].distance_from_earth) {
                Planet temp = planets[i];
                planets[i] = planets[j];
                planets[j] = temp;
            }
        }
    }
}

void print_planet_info(int index) {
    printf("Planet %d:\n", index);
    printf("Distance from Earth: %.2f\n", planets[index].distance_from_earth);
    printf("Population: %d\n", planets[index].population);
    printf("Technology level: %d\n\n", planets[index].technology_level);
}

int main() {
    generate_planets();
    sort_planets_by_distance();

    printf("Alien Invasion Probability Calculator\n\n");
    printf("There are %d planets in the universe.\n", num_planets);

    for (int i = 0; i < num_planets; i++) {
        print_planet_info(i);
    }

    return 0;
}