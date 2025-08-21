//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 100
#define MAX_MUTATIONS 10

const char NUCLEOTIDES[] = {'A', 'C', 'G', 'T'};

// Function to generate a random nucleotide sequence
void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];
    }
    sequence[length] = '\0';
}

// Function to mutate a sequence
void mutate_sequence(char *sequence, int mutations) {
    int length = strlen(sequence);
    for (int i = 0; i < mutations; i++) {
        int position = rand() % length;
        char original_nucleotide = sequence[position];
        char new_nucleotide;

        do {
            new_nucleotide = NUCLEOTIDES[rand() % 4];
        } while (new_nucleotide == original_nucleotide);
        
        sequence[position] = new_nucleotide;
    }
}

// Function to print a sequence with mutations
void print_sequence_with_mutations(const char *original, const char *mutated) {
    printf("Original: %s\n", original);
    printf("Mutated:  %s\n", mutated);
}

// Main Genome Sequencing Simulator
int main() {
    srand(time(NULL)); // Seed for randomness

    char original_sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];
    char mutated_sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];

    printf("Generating random nucleotide sequences...\n");
    
    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int length = rand() % (MAX_SEQUENCE_LENGTH - 50) + 50; // Length between 50 and MAX_SEQUENCE_LENGTH
        generate_random_sequence(original_sequences[i], length);
    }

    // Introduce mutations to the sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int mutations = rand() % MAX_MUTATIONS; // Random number of mutations
        strcpy(mutated_sequences[i], original_sequences[i]); // Copy original to mutated
        mutate_sequence(mutated_sequences[i], mutations);
        
        // Print the original and mutated sequences
        print_sequence_with_mutations(original_sequences[i], mutated_sequences[i]);
    }

    // Statistics about mutations
    printf("\nMutation Statistics:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        int original_length = strlen(original_sequences[i]);
        int mutated_length = strlen(mutated_sequences[i]);
        int num_differences = 0;

        // Count differences
        for (int j = 0; j < original_length; j++) {
            if (original_sequences[i][j] != mutated_sequences[i][j]) {
                num_differences++;
            }
        }

        printf("Sequence %d - Length: %d, Mutations Introduced: %d, Differences: %d\n",
               i + 1, original_length, mutated_sequences[i] != original_sequences[i], num_differences);
    }

    return 0;
}