//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SEQUENCES 100
#define MUTATION_RATE 0.01

typedef struct {
    char *sequence;
    int length;
} Genome;

void initialize_genome(Genome *genome, int length) {
    genome->length = length;
    genome->sequence = (char *)malloc((length + 1) * sizeof(char));
    if (genome->sequence == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    genome->sequence[length] = '\0';
}

void free_genome(Genome *genome) {
    free(genome->sequence);
}

void generate_random_sequence(Genome *genome) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < genome->length; i++) {
        genome->sequence[i] = nucleotides[rand() % 4];
    }
}

void introduce_mutation(Genome *genome) {
    for (int i = 0; i < genome->length; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) {
            // Mutate the nucleotide to another one
            const char nucleotides[] = "ACGT";
            char current = genome->sequence[i];
            char new_nucleotide;
            do {
                new_nucleotide = nucleotides[rand() % 4];
            } while (current == new_nucleotide); // Ensure it's a different nucleotide
            genome->sequence[i] = new_nucleotide;
        }
    }
}

void print_genomes(Genome *genomes, int count) {
    for (int i = 0; i < count; i++) {
        printf("Genome %d: %s\n", i + 1, genomes[i].sequence);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Genome genomes[NUM_SEQUENCES];
    
    // Initialize genomes
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        initialize_genome(&genomes[i], MAX_GENOME_LENGTH);
        generate_random_sequence(&genomes[i]);
    }
    
    // Print original genomes
    printf("Original Genomes:\n");
    print_genomes(genomes, NUM_SEQUENCES);
    
    // Mutate genomes
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        introduce_mutation(&genomes[i]);
    }

    // Print mutated genomes
    printf("\nMutated Genomes:\n");
    print_genomes(genomes, NUM_SEQUENCES);

    // Free memory
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        free_genome(&genomes[i]);
    }

    return 0;
}