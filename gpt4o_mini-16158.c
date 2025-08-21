//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_BASES 4
#define MAX_GENERATIONS 100

typedef struct {
    char* sequence;
    int fitness;
} Genome;

// Function prototypes
Genome* create_genome(int length);
void generate_random_sequence(Genome* genome);
void calculate_fitness(Genome* genome, const char* target);
void mutate_genome(Genome* genome);
void display_genome(const Genome* genome);
void free_genome(Genome* genome);

const char bases[NUM_BASES] = {'A', 'C', 'G', 'T'};

int main() {
    srand(time(NULL));

    const char* target_sequence = "ACGTACGTAGCTAGCTAGCTAGCTA";
    Genome* genome = create_genome(strlen(target_sequence));

    printf("Target Sequence: %s\n", target_sequence);

    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        generate_random_sequence(genome);
        calculate_fitness(genome, target_sequence);
        display_genome(genome);

        if (genome->fitness == strlen(target_sequence)) {
            printf("Target sequence matched in generation %d!\n", generation);
            break;
        }

        mutate_genome(genome);
    }

    free_genome(genome);
    return 0;
}

Genome* create_genome(int length) {
    Genome* genome = (Genome*) malloc(sizeof(Genome));
    genome->sequence = (char*) malloc(length + 1);
    genome->sequence[length] = '\0'; // Null-terminate the sequence
    genome->fitness = 0;
    return genome;
}

void generate_random_sequence(Genome* genome) {
    for (int i = 0; i < strlen(genome->sequence); i++) {
        genome->sequence[i] = bases[rand() % NUM_BASES];
    }
}

void calculate_fitness(Genome* genome, const char* target) {
    genome->fitness = 0;
    for (int i = 0; i < strlen(genome->sequence); i++) {
        if (genome->sequence[i] == target[i]) {
            genome->fitness++;
        }
    }
}

void mutate_genome(Genome* genome) {
    int mutation_point = rand() % strlen(genome->sequence);
    genome->sequence[mutation_point] = bases[rand() % NUM_BASES];
}

void display_genome(const Genome* genome) {
    printf("Genome Sequence: %s | Fitness: %d\n", genome->sequence, genome->fitness);
}

void free_genome(Genome* genome) {
    free(genome->sequence);
    free(genome);
}