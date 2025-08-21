//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GENOME_LENGTH 1000
#define MAX_SEQUENCES 10

const char NUCLEOTIDES[] = {'A', 'T', 'C', 'G'};

// Function to generate a random DNA sequence
void generate_sequence(char *sequence, int length) {
    for(int i = 0; i < length; i++) {
        int random_index = rand() % 4; // Choose a random nucleotide
        sequence[i] = NUCLEOTIDES[random_index];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to simulate sequencing by taking a part of the DNA sequence
void simulate_sequencing(char *original, char *sequenced, int length) {
    int start = rand() % (strlen(original) - length + 1); // Random start position
    strncpy(sequenced, original + start, length);
    sequenced[length] = '\0'; // Null-terminate the string
}

// Function to show the DNA sequence along with its simulated sequence
void display_sequences(const char *original, const char *sequenced) {
    printf("Original DNA Sequence: %s\n", original);
    printf("Simulated Sequencing Result: %s\n", sequenced);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int genome_length = rand() % (MAX_GENOME_LENGTH - 100) + 100; // Minimum length of 100

    // Creating an array to hold the original DNA sequence
    char original_sequence[MAX_GENOME_LENGTH + 1];
    generate_sequence(original_sequence, genome_length);

    // Prepare to store simulated sequences
    char simulated_sequences[MAX_SEQUENCES][MAX_GENOME_LENGTH + 1];

    printf("Welcome to the Genome Sequencing Simulator!\n");
    printf("Generating a random DNA sequence of length %d...\n", genome_length);
    printf("Your Random DNA Sequence: %s\n", original_sequence);

    // Simulate sequencing multiple times
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        int sequenced_length = rand() % (genome_length / 10) + 1; // Random length up to 10% of genome
        simulate_sequencing(original_sequence, simulated_sequences[i], sequenced_length);
        printf("\nSimulating sequencing #%d of length %d...\n", i + 1, sequenced_length);
        display_sequences(original_sequence, simulated_sequences[i]);
    }

    printf("\nSimulation complete! Happy sequencing!\n");
    return 0;
}