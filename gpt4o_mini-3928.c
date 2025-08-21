//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define NUM_SEQUENCES 10
#define MAX_MUTATIONS 5

const char *nucleotides = "ACGT";

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void mutate_sequence(char *sequence, int mutation_count) {
    int length = strlen(sequence);
    for (int i = 0; i < mutation_count; i++) {
        int position = rand() % length;
        char original_nucleotide = sequence[position];
        char new_nucleotide;

        // Generate a new nucleotide different from the original
        do {
            new_nucleotide = nucleotides[rand() % 4];
        } while (new_nucleotide == original_nucleotide);

        sequence[position] = new_nucleotide;
    }
}

void print_sequence(const char *name, const char *sequence) {
    printf("%s: %s\n", name, sequence);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char sequences[NUM_SEQUENCES][MAX_SEQUENCE_LENGTH + 1];
    char sequence_names[NUM_SEQUENCES][50];

    // Generate random sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        snprintf(sequence_names[i], sizeof(sequence_names[i]), "Sequence_%d", i + 1);
        generate_random_sequence(sequences[i], 50 + rand() % 951); // Random length between 50 to 1000
        print_sequence(sequence_names[i], sequences[i]);
    }
    
    printf("\n--- Mutated Sequences ---\n");

    // Generate and mutate sequences
    for (int i = 0; i < NUM_SEQUENCES; i++) {
        char mutated_sequence[MAX_SEQUENCE_LENGTH + 1];
        strcpy(mutated_sequence, sequences[i]);

        int mutations = rand() % MAX_MUTATIONS + 1; // Random mutations between 1 and 5
        mutate_sequence(mutated_sequence, mutations);
        print_sequence(sequence_names[i], mutated_sequence);
    }

    return 0;
}