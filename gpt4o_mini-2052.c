//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUMBER_OF_SEQUENCES 5
#define MUTATION_RATE 0.05 // 5% mutation rate

typedef struct {
    char sequence[SEQUENCE_LENGTH + 1]; // +1 for null terminator
} Genome;

void generate_random_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null terminate the string
}

void mutate_sequence(char *sequence, float mutation_rate) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((float)rand() / RAND_MAX < mutation_rate) {
            char original_nucleotide = sequence[i];
            char new_nucleotide;
            do {
                new_nucleotide = "ACGT"[rand() % 4]; // Pick a new nucleotide
            } while (new_nucleotide == original_nucleotide);
            sequence[i] = new_nucleotide; // Mutate the sequence
        }
    }
}

void print_sequence(const char *sequence) {
    printf("%s\n", sequence);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Genome genomes[NUMBER_OF_SEQUENCES];
    
    printf("=== Retro Genome Sequencing Simulator ===\n\n");
    
    // Generate original sequences
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        generate_random_sequence(genomes[i].sequence, SEQUENCE_LENGTH);
        printf("Original Sequence %d: ", i + 1);
        print_sequence(genomes[i].sequence);
    }
    
    printf("\n=== Mutated Sequences ===\n\n");
    
    // Generate mutated sequences
    for (int i = 0; i < NUMBER_OF_SEQUENCES; i++) {
        char original_sequence[SEQUENCE_LENGTH + 1];
        strcpy(original_sequence, genomes[i].sequence); // Store the original
        mutate_sequence(genomes[i].sequence, MUTATION_RATE);
        
        printf("Original Sequence %d: ", i + 1);
        print_sequence(original_sequence);
        printf("Mutated Sequence %d: ", i + 1);
        print_sequence(genomes[i].sequence);
        printf("\n");
    }

    printf("=== End of Genome Sequencing Simulation ===\n");

    return 0;
}