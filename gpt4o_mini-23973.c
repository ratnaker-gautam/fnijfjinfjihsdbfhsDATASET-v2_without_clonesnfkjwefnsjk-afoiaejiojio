//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define NUM_SAMPLES 10
#define SEQUENCING_ERROR_CHANCE 5 // Percent chance of an error
#define BASES "ACGT"

// Function prototypes
void generate_random_sequence(char *sequence, size_t length);
void introduce_sequencing_error(char *sequence, size_t length);
void print_sequence(const char *sequence, size_t length);
void simulate_genome_sequencing();

int main() {
    printf("Welcome to the Exciting Genome Sequencing Simulator!\n");
    printf("Loading...\n");
    srand(time(NULL)); // Seed the random number generator

    simulate_genome_sequencing();

    printf("Simulation complete! Thank you for using the Genome Sequencing Simulator!\n");
    return 0;
}

// Simulates sequencing of multiple genome samples
void simulate_genome_sequencing() {
    for (int sample = 0; sample < NUM_SAMPLES; ++sample) {
        printf("\n--- Sample %d ---\n", sample + 1);
        
        char original_sequence[MAX_GENOME_LENGTH + 1]; // +1 for null terminator
        generate_random_sequence(original_sequence, MAX_GENOME_LENGTH);

        printf("Original Sequence: ");
        print_sequence(original_sequence, MAX_GENOME_LENGTH);

        // Introduce some random errors
        introduce_sequencing_error(original_sequence, MAX_GENOME_LENGTH);
        printf("Sequenced with potential errors: ");
        print_sequence(original_sequence, MAX_GENOME_LENGTH);
    }
}

// Generates a random sequence of A, C, G, T bases
void generate_random_sequence(char *sequence, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        sequence[i] = BASES[rand() % strlen(BASES)];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Introduces random sequencing errors into the sequence
void introduce_sequencing_error(char *sequence, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        if (rand() % 100 < SEQUENCING_ERROR_CHANCE) {
            // Introduce an error by changing the base
            char original_base = sequence[i];
            char new_base;
            do {
                new_base = BASES[rand() % strlen(BASES)];
            } while (new_base == original_base); // Ensure the new base is different

            sequence[i] = new_base; // Introduce the error
        }
    }
}

// Utility function to print the sequence in a readable format
void print_sequence(const char *sequence, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        printf("%c", sequence[i]);
    }
    printf("\n");
}