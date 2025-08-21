//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES "ACGT"
#define SEQUENCE_LENGTH 100
#define POPULATION_SIZE 10
#define MUTATION_RATE 0.01

typedef struct {
    char sequence[SEQUENCE_LENGTH + 1];
    double fitness;
} Genome;

void generate_sequence(Genome *genome) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        genome->sequence[i] = BASES[rand() % 4];
    }
    genome->sequence[SEQUENCE_LENGTH] = '\0';
}

double calculate_fitness(Genome *genome, const char *target) {
    double score = 0.0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (genome->sequence[i] == target[i]) {
            score += 1.0;
        }
    }
    return score / SEQUENCE_LENGTH; // fitness is proportional to match
}

void mutate_sequence(Genome *genome) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) {
            genome->sequence[i] = BASES[rand() % 4];
        }
    }
}

void print_genome(Genome *genome) {
    printf("Sequence: %s | Fitness: %.2f\n", genome->sequence, genome->fitness);
}

void select_fittest(Genome population[], Genome *fittest) {
    *fittest = population[0];
    for (int i = 1; i < POPULATION_SIZE; i++) {
        if (population[i].fitness > fittest->fitness) {
            *fittest = population[i];
        }
    }
}

void evolve_population(Genome population[], const char *target) {
    for (int i = 0; i < POPULATION_SIZE; i++) {
        population[i].fitness = calculate_fitness(&population[i], target);
    }

    Genome fittest;
    select_fittest(population, &fittest);
    
    printf("Fittest Genome:\n");
    print_genome(&fittest);
    
    for (int i = 0; i < POPULATION_SIZE; i++) {
        if (strcmp(population[i].sequence, fittest.sequence) != 0) {
            mutate_sequence(&population[i]);
        }
    }
}

int main() {
    srand(time(NULL));
    
    char target_sequence[SEQUENCE_LENGTH + 1] = "ACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGTACGT";
    
    Genome population[POPULATION_SIZE];
    
    printf("Initializing cybernetic genome sequences...\n");
    
    for (int i = 0; i < POPULATION_SIZE; i++) {
        generate_sequence(&population[i]);
    }
    
    for (int generations = 0; generations < 100; generations++) {
        printf("\n--- Generation %d ---\n", generations);
        evolve_population(population, target_sequence);
    }
    
    printf("\nFinal Genome After Evolution:\n");
    
    Genome fittest_final;
    select_fittest(population, &fittest_final);
    print_genome(&fittest_final);
    
    printf("\nCyberpunk Genome Sequencing Simulation Complete.\n");
    
    return 0;
}