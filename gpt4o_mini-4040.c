//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 10
#define MAX_MISMATCHES 3
#define DNA_BASES "ACGT"

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        int index = rand() % 4;
        sequence[i] = DNA_BASES[index];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to create random reads from the original sequence
void generate_reads(const char *sequence, char reads[NUM_READS][MAX_READ_LENGTH]) {
    int seq_length = strlen(sequence);
    for (int i = 0; i < NUM_READS; i++) {
        int start_index = rand() % (seq_length - MAX_READ_LENGTH);
        strncpy(reads[i], sequence + start_index, MAX_READ_LENGTH);
        reads[i][MAX_READ_LENGTH] = '\0'; // Null-terminate the read
    }
}

// Function to simulate mismatches in the reads
void introduce_mismatches(char *read, int num_mismatches) {
    for (int i = 0; i < num_mismatches; i++) {
        int index = rand() % MAX_READ_LENGTH;
        char original_base = read[index];
        char new_base;
        do {
            int new_base_index = rand() % 4;
            new_base = DNA_BASES[new_base_index];
        } while (new_base == original_base); // Ensure the new base is different
        read[index] = new_base; // Introduce the mismatch
    }
}

// Function to display the generated sequence and reads
void display_sequence_and_reads(const char *sequence, char reads[NUM_READS][MAX_READ_LENGTH]) {
    printf("Original Sequence: %s\n", sequence);
    printf("\nGenerated Reads:\n");
    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %d: %s\n", i + 1, reads[i]);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a random DNA sequence
    char original_sequence[MAX_SEQUENCE_LENGTH];
    generate_random_sequence(original_sequence, MAX_SEQUENCE_LENGTH - 1);

    // Generate reads from the original sequence
    char reads[NUM_READS][MAX_READ_LENGTH + 1]; // Allocate extra space for null-termination
    generate_reads(original_sequence, reads);

    // Introduce random mismatches in the reads
    for (int i = 0; i < NUM_READS; i++) {
        int num_mismatches = rand() % (MAX_MISMATCHES + 1); // Up to MAX_MISMATCHES mismatches
        introduce_mismatches(reads[i], num_mismatches);
    }

    // Display the original sequence and the modified reads
    display_sequence_and_reads(original_sequence, reads);

    return 0;
}