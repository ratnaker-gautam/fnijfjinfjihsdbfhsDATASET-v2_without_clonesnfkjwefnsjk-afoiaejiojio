//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define POP_SIZE 50
#define GENERATIONS 20
#define FITNESS_FUNCTION(x) (x * x)

typedef struct {
    int id;
    int fitness;
    int genes[5]; // 5 genes, each a binary digit (0 or 1)
} organism_t;

void init_population(organism_t *population) {
    int i;
    for (i = 0; i < POP_SIZE; i++) {
        population[i].id = i;
        population[i].fitness = 0;
        for (int j = 0; j < 5; j++) {
            population[i].genes[j] = (rand() % 2) ? 1 : 0;
        }
    }
}

void print_population(organism_t *population) {
    int i;
    for (i = 0; i < POP_SIZE; i++) {
        printf("%d: fitness = %d, genes = {%d, %d, %d, %d, %d}\n",
               i, population[i].fitness, population[i].genes[0], population[i].genes[1],
               population[i].genes[2], population[i].genes[3], population[i].genes[4]);
    }
}

void evolve_population(organism_t *population) {
    int i, j, k;
    for (i = 0; i < POP_SIZE; i++) {
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 5; k++) {
                if (rand() % 100 < 5) { // 5% chance of mutation
                    population[i].genes[j] ^= (1 << k); // toggle bit k in gene j
                }
            }
        }
    }
}

int select_fittest(organism_t *population, int size) {
    int i, fitness_max = 0, best_id = 0;
    for (i = 0; i < size; i++) {
        if (population[i].fitness > fitness_max) {
            fitness_max = population[i].fitness;
            best_id = i;
        }
    }
    return best_id;
}

void apply_selection(organism_t *population, int size) {
    int best_id = select_fittest(population, size);
    population[best_id].fitness += 10; // apply selection pressure
}

void apply_crossover(organism_t *population, int size) {
    int i, j, k;
    for (i = 0; i < size; i++) {
        if (rand() % 100 < 5) { // 5% chance of crossover
            j = (rand() % (i + 1)) % size; // choose a random parent
            k = (rand() % 5); // choose a random crossover point
            population[i].genes[k] = population[j].genes[k];
        }
    }
}

void main() {
    srand(time(NULL)); // seed the random number generator
    organism_t population[POP_SIZE];
    init_population(population);

    for (int generation = 0; generation < GENERATIONS; generation++) {
        // apply selection
        apply_selection(population, POP_SIZE);

        // apply crossover
        apply_crossover(population, POP_SIZE);

        // evolve the population
        evolve_population(population);

        // print the current population
        print_population(population);
    }
}