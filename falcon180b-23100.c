//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CIVILIZATIONS 1000
#define MAX_NUM_PLANETS 10000
#define MAX_NUM_YEARS 100000

typedef struct {
    int num_civilizations;
    int num_planets;
    int num_years;
    int num_invasions;
} Simulation;

void initialize_simulation(Simulation *simulation) {
    simulation->num_civilizations = 0;
    simulation->num_planets = 0;
    simulation->num_years = 0;
    simulation->num_invasions = 0;
}

void generate_random_civilization(Simulation *simulation) {
    simulation->num_civilizations++;
}

void generate_random_planet(Simulation *simulation) {
    simulation->num_planets++;
}

void run_simulation(Simulation *simulation) {
    int num_invasions = 0;
    for (int i = 0; i < simulation->num_civilizations; i++) {
        for (int j = 0; j < simulation->num_planets; j++) {
            if (rand() % 100 < 1) { // 1% chance of invasion per planet per year
                num_invasions++;
            }
        }
    }
    simulation->num_invasions += num_invasions;
    simulation->num_years++;
}

void print_simulation_results(Simulation *simulation) {
    double invasion_probability = (double)simulation->num_invasions / (simulation->num_civilizations * simulation->num_planets * simulation->num_years);
    printf("Invasion probability: %.2f%%\n", invasion_probability * 100);
}

int main() {
    Simulation simulation;
    initialize_simulation(&simulation);

    int num_civilizations = rand() % MAX_NUM_CIVILIZATIONS + 1;
    for (int i = 0; i < num_civilizations; i++) {
        generate_random_civilization(&simulation);
    }

    int num_planets = rand() % MAX_NUM_PLANETS + 1;
    for (int i = 0; i < num_planets; i++) {
        generate_random_planet(&simulation);
    }

    int num_years = rand() % MAX_NUM_YEARS + 1;
    for (int i = 0; i < num_years; i++) {
        run_simulation(&simulation);
    }

    print_simulation_results(&simulation);

    return 0;
}