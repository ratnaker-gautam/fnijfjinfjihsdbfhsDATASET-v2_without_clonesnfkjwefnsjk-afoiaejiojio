//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000 // Maximum length of DNA sequence
#define SEQUENCES 10    // Number of sequences to generate
#define MUTATIONS 5     // Number of mutations per sequence

// Function declarations
void generate_random_sequence(char *sequence, int length);
void mutate_sequence(char *sequence, int mutations);
void print_sequence(const char *sequence);
void simulate_genome_sequencing();

int main() {
    srand(time(NULL)); // Seed random number generator
    printf("Welcome to the Genome Sequencing Simulator!\n");
    simulate_genome_sequencing();
    return 0;
}

// Generates a random DNA sequence of specified length
void generate_random_sequence(char *sequence, int length) {
    const char bases[] = "ACGT"; // DNA bases
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4]; // Randomly select a base
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Mutates a given DNA sequence by randomly changing base pairs
void mutate_sequence(char *sequence, int mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < mutations; i++) {
        int position = rand() % length; // Random position to mutate
        char original_base = sequence[position];
        char new_base;
        
        // Generate a new base that is different from the original
        do {
            new_base = "ACGT"[rand() % 4];
        } while (new_base == original_base);
        
        sequence[position] = new_base; // Apply the mutation
    }
}

// Prints the DNA sequence in a formatted way
void print_sequence(const char *sequence) {
    printf("%s\n", sequence);
}

// Simulates genome sequencing by generating and mutating sequences
void simulate_genome_sequencing() {
    char original_sequence[MAX_LENGTH];
    char mutated_sequence[MAX_LENGTH];
    
    for (int i = 0; i < SEQUENCES; i++) {
        printf("Generating sequence %d...\n", i + 1);
        generate_random_sequence(original_sequence, rand() % (MAX_LENGTH - 1) + 1); // Random length
        strcpy(mutated_sequence, original_sequence); // Copy to mutation sequence
        
        printf("Original Sequence: ");
        print_sequence(original_sequence); // Print original sequence

        // Simulating mutations
        mutate_sequence(mutated_sequence, MUTATIONS);
        printf("Mutated Sequence: ");
        print_sequence(mutated_sequence); // Print mutated sequence
        printf("----------------------------------\n");
    }
}