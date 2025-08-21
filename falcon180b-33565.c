//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100
#define PROBABILITY_OF_INVASION 0.01

typedef struct {
    int year;
    int invaded;
} Simulation;

int main(int argc, char **argv) {
    srand(time(NULL));
    Simulation simulation = {0};
    int aliens_invaded = 0;
    int years_passed = 0;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("This program will run %d simulations over %d years.\n", MAX_ALIENS, MAX_YEARS);
    printf("Each year, there is a %d%% chance of an alien invasion.\n", PROBABILITY_OF_INVASION * 100);
    printf("Let's see how many times Earth is invaded...\n\n");

    while (years_passed < MAX_YEARS) {
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (rand() % 100 <= PROBABILITY_OF_INVASION * 100) {
                simulation.year = years_passed + 1;
                simulation.invaded = 1;
                aliens_invaded++;
            } else {
                simulation.year = 0;
                simulation.invaded = 0;
            }
            printf("%d: ", i+1);
            for (int j = 0; j < simulation.year; j++) {
                printf(".");
            }
            if (simulation.invaded) {
                printf("X");
            } else {
                printf("O");
            }
            printf("\n");
        }
        years_passed++;
    }

    printf("\n%d out of %d simulations resulted in an alien invasion.\n", aliens_invaded, MAX_ALIENS * MAX_YEARS);

    return 0;
}