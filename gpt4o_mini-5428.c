//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10
#define BASES "ACGT"

// Function to generate a random nucleotide
char random_nucleotide() {
    return BASES[rand() % 4];
}

// Function to generate a random DNA sequence
void generate_sequence(char *sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        sequence[i] = random_nucleotide();
    }
    sequence[SEQUENCE_LENGTH] = '\0'; // Null-terminate the string
}

// Function to simulate mutations in the genome
void simulate_mutation(char *sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (rand() % 100 < 5) { // 5% mutation chance
            sequence[i] = random_nucleotide();
        }
    }
}

// Function to print the sequences
void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

// Function to write sequences to a file
void write_sequences_to_file(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    FILE *file = fopen("sequences.txt", "w");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        fprintf(file, "%s\n", sequences[i]);
    }
    
    fclose(file);
}

// Function to read sequences from a file
void read_sequences_from_file(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    FILE *file = fopen("sequences.txt", "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }
    
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        if (fgets(sequences[i], SEQUENCE_LENGTH + 1, file) == NULL) {
            break; // Break if there are no more lines to read
        }
        sequences[i][strcspn(sequences[i], "\n")] = 0; // Remove newline character
    }
    
    fclose(file);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Array to hold the sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate the initial sequences
    printf("Generating initial sequences...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_sequence(sequences[i]);
    }

    // Print the original sequences
    print_sequences(sequences);
    
    // Simulate mutations
    printf("\nSimulating mutations...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        simulate_mutation(sequences[i]);
    }

    // Print the mutated sequences
    print_sequences(sequences);
    
    // Write sequences to a file
    write_sequences_to_file(sequences);
    printf("\nSequences written to sequences.txt.\n");

    // Read sequences from the file
    printf("\nReading sequences from file...\n");
    char file_sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    read_sequences_from_file(file_sequences);
    print_sequences(file_sequences);
    
    return 0;
}