//GEMINI-pro DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define POPULATION_SIZE 100
#define GENERATIONS 100
#define MUTATION_RATE 0.01

// Create a population of individuals
typedef struct {
    double x;
    double y;
} individual;

individual population[POPULATION_SIZE];

// Initialize the population
void initialize_population() {
    for (int i = 0; i < POPULATION_SIZE; i++) {
        population[i].x = (double)rand() / RAND_MAX;
        population[i].y = (double)rand() / RAND_MAX;
    }
}

// Calculate the fitness of an individual
double fitness(individual ind) {
    return ind.x * ind.x + ind.y * ind.y;
}

// Select an individual for reproduction
individual select_parent() {
    double total_fitness = 0;
    for (int i = 0; i < POPULATION_SIZE; i++) {
        total_fitness += fitness(population[i]);
    }

    double r = (double)rand() / RAND_MAX;
    double cumulative_fitness = 0;
    for (int i = 0; i < POPULATION_SIZE; i++) {
        cumulative_fitness += fitness(population[i]) / total_fitness;
        if (cumulative_fitness >= r) {
            return population[i];
        }
    }

    return population[0];  // Fallback
}

// Crossover two individuals
individual crossover(individual parent1, individual parent2) {
    individual child;
    child.x = (parent1.x + parent2.x) / 2;
    child.y = (parent1.y + parent2.y) / 2;
    return child;
}

// Mutate an individual
void mutate(individual *ind) {
    if ((double)rand() / RAND_MAX < MUTATION_RATE) {
        ind->x += (double)rand() / RAND_MAX;
    }
    if ((double)rand() / RAND_MAX < MUTATION_RATE) {
        ind->y += (double)rand() / RAND_MAX;
    }
}

// Replace the old population with the new population
void replace_population() {
    for (int i = 0; i < POPULATION_SIZE; i++) {
        population[i] = crossover(select_parent(), select_parent());
        mutate(&population[i]);
    }
}

// Main loop
int main() {
    srand(time(NULL));
    initialize_population();

    for (int generation = 0; generation < GENERATIONS; generation++) {
        replace_population();

        // Print the best individual
        double best_fitness = 0;
        individual best_ind;
        for (int i = 0; i < POPULATION_SIZE; i++) {
            if (fitness(population[i]) > best_fitness) {
                best_ind = population[i];
                best_fitness = fitness(population[i]);
            }
        }
        printf("Generation %d: Best fitness %lf\n", generation, best_fitness);
    }

    return 0;
}