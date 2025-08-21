//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100  // Length of the genome sequence
#define ERROR_RATE 0.1       // Rate of sequencing errors

char nucleotides[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_dna_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Select a random nucleotide
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing with errors
void simulate_sequencing_with_errors(char *original, char *altered, int length, float error_rate) {
    for (int i = 0; i < length; i++) {
        // Introduce errors based on the error rate
        if (((float)rand() / RAND_MAX) < error_rate) {
            altered[i] = nucleotides[rand() % 4]; // Randomly change to another nucleotide
        } else {
            altered[i] = original[i]; // Keep the original nucleotide
        }
    }
    altered[length] = '\0'; // Null-terminate the altered string
}

// Function to save sequences to a file
void save_sequences_to_file(const char *filename, char *original, char *altered) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file for writing.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Original Sequence: %s\n", original);
    fprintf(file, "Altered Sequence: %s\n", altered);
    
    fclose(file);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator

    char original[SEQUENCE_LENGTH + 1]; // +1 for null-terminator
    char altered[SEQUENCE_LENGTH + 1];

    // Generate the original DNA sequence
    generate_dna_sequence(original, SEQUENCE_LENGTH);
    
    // Simulate the sequencing process with errors
    simulate_sequencing_with_errors(original, altered, SEQUENCE_LENGTH, ERROR_RATE);

    // Print sequences to the console
    printf("Original Sequence: %s\n", original);
    printf("Altered Sequence:  %s\n", altered);

    // Save sequences to a file
    save_sequences_to_file("sequences.txt", original, altered);

    printf("Sequences saved to 'sequences.txt'.\n");

    return 0;
}