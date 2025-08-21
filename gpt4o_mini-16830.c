//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1000       // Maximum length of DNA sequence
#define NUM_SEQUENCES 10      // Number of sequences to simulate
#define MUTATION_RATE 0.01    // Probability of mutation per base pair
#define SEQUENCE_LENGTH 100    // Length of each sequence

char *generate_sequence(int length);
void mutate_sequence(char *sequence);
void analyze_sequences(char sequences[][SEQUENCE_LENGTH + 1], int count);
void print_sequence(char *sequence, int length);

int main() {
    srand(time(NULL)); // Seed random number generator

    // Array to hold generated sequences
    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];

    // Generate random DNA sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        strcpy(sequences[i], generate_sequence(SEQUENCE_LENGTH));
        printf("Original Sequence %d: ", i + 1);
        print_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Introduce mutations into the sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        mutate_sequence(sequences[i]);
        printf("Mutated Sequence %d: ", i + 1);
        print_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Analyze the sequences
    analyze_sequences(sequences, NUM_SEQUENCES);
    
    return 0;
}

// Function to generate a random DNA sequence
char *generate_sequence(int length) {
    char *sequence = malloc(length + 1);
    if (!sequence) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    const char bases[] = {'A', 'T', 'C', 'G'};
    for (int i = 0; i < length; i++) {
        sequence[i] = bases[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
    return sequence;
}

// Function to mutate a sequence
void mutate_sequence(char *sequence) {
    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        if ((double)rand() / RAND_MAX < MUTATION_RATE) {
            const char bases[] = {'A', 'T', 'C', 'G'};
            char original_base = sequence[i];
            char new_base;

            // Ensure new base is different from original base
            do {
                new_base = bases[rand() % 4];
            } while (new_base == original_base);
            
            sequence[i] = new_base; // Mutate the base
        }
    }
}

// Function to analyze the generated sequences
void analyze_sequences(char sequences[][SEQUENCE_LENGTH + 1], int count) {
    int total_length = count * SEQUENCE_LENGTH;
    int base_count[4] = {0}; // A, T, C, G count

    // Count the occurrences of each base
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < SEQUENCE_LENGTH; j++) {
            switch (sequences[i][j]) {
                case 'A': base_count[0]++; break;
                case 'T': base_count[1]++; break;
                case 'C': base_count[2]++; break;
                case 'G': base_count[3]++; break;
            }
        }
    }

    // Print the analysis results
    printf("\nAnalysis Results:\n");
    printf("Total Sequences: %d\n", count);
    printf("Total Length: %d\n", total_length);
    printf("A: %d (%.2f%%)\n", base_count[0], (base_count[0] / (double)total_length) * 100);
    printf("T: %d (%.2f%%)\n", base_count[1], (base_count[1] / (double)total_length) * 100);
    printf("C: %d (%.2f%%)\n", base_count[2], (base_count[2] / (double)total_length) * 100);
    printf("G: %d (%.2f%%)\n", base_count[3], (base_count[3] / (double)total_length) * 100);
}

// Function to print a DNA sequence
void print_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        putchar(sequence[i]);
    }
    putchar('\n');
}