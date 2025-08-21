//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 50
#define NUM_OF_SEQUENCES 10
#define ALPHABET "ACGT"

// Function prototypes
void generate_random_sequence(char *sequence, int length);
void mutate_sequence(char *sequence, int position);
void print_sequences(char sequences[NUM_OF_SEQUENCES][SEQUENCE_LENGTH]);
void compare_sequences(char sequences[NUM_OF_SEQUENCES][SEQUENCE_LENGTH]);

int main() {
    srand(time(NULL));
    
    char sequences[NUM_OF_SEQUENCES][SEQUENCE_LENGTH];

    // Generate random sequences
    for (int i = 0; i < NUM_OF_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print generated sequences
    printf("Generated Genome Sequences:\n");
    print_sequences(sequences);

    // Mutate a random position in each sequence
    for (int i = 0; i < NUM_OF_SEQUENCES; i++) {
        int position = rand() % SEQUENCE_LENGTH;
        mutate_sequence(sequences[i], position);
    }

    // Print mutated sequences
    printf("\nMutated Genome Sequences:\n");
    print_sequences(sequences);

    // Compare sequences
    printf("\nComparing Sequences:\n");
    compare_sequences(sequences);

    return 0;
}

// Function to generate a random DNA sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = ALPHABET[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

// Function to mutate a sequence at a specified position
void mutate_sequence(char *sequence, int position) {
    char original = sequence[position];
    char new_char;
    
    do {
        new_char = ALPHABET[rand() % 4];
    } while (new_char == original); // Ensure new char is different from original
    
    sequence[position] = new_char;
}

// Function to print all sequences
void print_sequences(char sequences[NUM_OF_SEQUENCES][SEQUENCE_LENGTH]) {
    for (int i = 0; i < NUM_OF_SEQUENCES; i++) {
        printf("Sequence %02d: %s\n", i + 1, sequences[i]);
    }
}

// Function to compare sequences and print similarities
void compare_sequences(char sequences[NUM_OF_SEQUENCES][SEQUENCE_LENGTH]) {
    for (int i = 0; i < NUM_OF_SEQUENCES; i++) {
        for (int j = i + 1; j < NUM_OF_SEQUENCES; j++) {
            int similarities = 0;
            for (int k = 0; k < SEQUENCE_LENGTH; k++) {
                if (sequences[i][k] == sequences[j][k]) {
                    similarities++;
                }
            }
            printf("Comparison between Sequence %02d and Sequence %02d: %d identical nucleotides.\n", i + 1, j + 1, similarities);
        }
    }
}