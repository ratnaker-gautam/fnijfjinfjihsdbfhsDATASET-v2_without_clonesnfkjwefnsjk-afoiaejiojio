//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 5

const char *nucleotides = "ACGT";

char* generate_random_sequence(int length) {
    char *sequence = (char*)malloc((length + 1) * sizeof(char));
    if (!sequence) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0';
    return sequence;
}

void mutate_sequence(char* sequence, int max_mutations) {
    int mutations = rand() % max_mutations + 1;
    for (int i = 0; i < mutations; i++) {
        int pos = rand() % strlen(sequence);
        sequence[pos] = nucleotides[rand() % 4];
    }
}

void print_sequences(char **sequences, int count) {
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
}

void free_sequences(char **sequences, int count) {
    for (int i = 0; i < count; i++) {
        free(sequences[i]);
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    char *sequences[NUM_SEQUENCES];

    // Generate original sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        sequences[i] = generate_random_sequence(SEQUENCE_LENGTH);
    }

    // Print original sequences
    printf("Original Sequences:\n");
    print_sequences(sequences, NUM_SEQUENCES);
    printf("\n");

    // Generate mutated sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char *mutated_sequence = strdup(sequences[i]);
        if (!mutated_sequence) {
            fprintf(stderr, "Memory allocation failed!\n");
            free_sequences(sequences, NUM_SEQUENCES);
            exit(EXIT_FAILURE);
        }
        mutate_sequence(mutated_sequence, MAX_MUTATIONS);
        printf("Mutated Sequence %d: %s\n", i + 1, mutated_sequence);
        free(mutated_sequence);
    }

    // Free the original sequences
    free_sequences(sequences, NUM_SEQUENCES);

    return 0;
}