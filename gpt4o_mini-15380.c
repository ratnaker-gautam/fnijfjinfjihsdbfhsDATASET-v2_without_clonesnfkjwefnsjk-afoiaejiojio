//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 10

// A function that generates a random nucleotide sequence
void generate_sequence(char *sequence, int length) {
    const char nucleotides[] = "ACGT";
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// A function that calculates the GC content of a sequence
float calculate_gc_content(const char *sequence) {
    int gc_count = 0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (sequence[i] == 'G' || sequence[i] == 'C') {
            gc_count++;
        }
    }
    return (float)gc_count / SEQUENCE_LENGTH * 100; // Return GC content percentage
}

// A function to compare two sequences and return the number of matches
int compare_sequences(const char *seq1, const char *seq2) {
    int matches = 0;
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if (seq1[i] == seq2[i]) {
            matches++;
        }
    }
    return matches;
}

// A function to stimulate the sequencing process
void simulate_sequencing(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("Simulating genome sequencing...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }

    printf("\nCalculating GC content...\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        float gc_content = calculate_gc_content(sequences[i]);
        printf("GC Content of Sequence %d: %.2f%%\n", i + 1, gc_content);
    }

    printf("\nComparison of sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        for (int j = i + 1; j < NUM_SEQUENCES; j++) {
            int matches = compare_sequences(sequences[i], sequences[j]);
            printf("Matches between Sequence %d and Sequence %d: %d\n", i + 1, j + 1, matches);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    
    // Generate random nucleotide sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Simulate the genome sequencing
    simulate_sequencing(sequences);

    return 0;
}