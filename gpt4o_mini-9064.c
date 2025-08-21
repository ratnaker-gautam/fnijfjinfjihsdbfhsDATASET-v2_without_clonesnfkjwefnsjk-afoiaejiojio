//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUM_SEQUENCES 5
#define BASES "ACGT"
#define MAX_MUTATIONS 5

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = BASES[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void mutate_sequence(const char *original, char *mutated, int mutation_count) {
    strcpy(mutated, original);
    int length = strlen(original);

    for (int i = 0; i < mutation_count; i++) {
        int position = rand() % length;
        char new_base = BASES[rand() % 4];
        mutated[position] = new_base;
    }
}

void print_sequences(char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1]) {
    printf("\nGenerated Sequences:\n");
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        printf("%d: %s\n", i + 1, sequences[i]);
    }
}

void print_mutations(char original[SEQUENCE_LENGTH + 1], char mutated[SEQUENCE_LENGTH + 1]) {
    printf("\nOriginal: %s\n", original);
    printf("Mutated:  %s\n", mutated);
}

int main() {
    srand((unsigned int)time(NULL)); // Seed the random number generator

    char sequences[NUM_SEQUENCES][SEQUENCE_LENGTH + 1];
    char mutated_sequence[SEQUENCE_LENGTH + 1];
    int total_mutations = rand() % (MAX_MUTATIONS + 1); // Random number of mutations

    // Generate sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        generate_random_sequence(sequences[i], SEQUENCE_LENGTH);
    }

    // Print generated sequences
    print_sequences(sequences);

    // Mutate and print the first sequence
    mutate_sequence(sequences[0], mutated_sequence, total_mutations);
    print_mutations(sequences[0], mutated_sequence);

    return 0;
}