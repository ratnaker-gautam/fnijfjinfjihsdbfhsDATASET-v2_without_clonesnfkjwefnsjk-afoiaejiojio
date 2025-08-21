//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 5
#define ALPHABET "ACGT"
#define MUTATION_RATE 0.05

typedef struct {
    char sequence[MAX_GENOME_LENGTH + 1];
} Genome;

void generate_random_genome(Genome *genome, int length) {
    if (length > MAX_GENOME_LENGTH) {
        length = MAX_GENOME_LENGTH;
    }
    for (int i = 0; i < length; i++) {
        genome->sequence[i] = ALPHABET[rand() % 4]; // Randomly select A, C, G, T
    }
    genome->sequence[length] = '\0'; // Null terminate the string
}

void mutate_genome(Genome *genome) {
    int length = strlen(genome->sequence);
    for (int i = 0; i < length; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) {
            genome->sequence[i] = ALPHABET[rand() % 4]; // Change to a different base
        }
    }
}

void print_genome(const Genome *genome) {
    printf("%s\n", genome->sequence);
}

void simulate_genome_sequencing(int number_of_sequences) {
    Genome genomes[NUM_SEQUENCES];

    printf("Generating Random Genomes:\n");
    for (int i = 0; i < number_of_sequences; i++) {
        generate_random_genome(&genomes[i], rand() % (MAX_GENOME_LENGTH + 1));
        print_genome(&genomes[i]);
    }

    printf("\nMutating Genomes:\n");
    for (int i = 0; i < number_of_sequences; i++) {
        mutate_genome(&genomes[i]);
        print_genome(&genomes[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    simulate_genome_sequencing(NUM_SEQUENCES);
    return 0;
}