//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQUENCE_LENGTH 100
#define NUCLEOTIDES "ACGT"
#define MAX_MUTATIONS 5

typedef struct {
    char original[SEQUENCE_LENGTH + 1];
    char mutated[SEQUENCE_LENGTH + 1];
    int mutations;
} Sequence;

void generate_random_sequence(char *sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = NUCLEOTIDES[rand() % 4];
    }
    sequence[length] = '\0'; // Null-terminate the string
}

void mutate_sequence(Sequence *seq) {
    // Copy the original sequence to mutated sequence
    strcpy(seq->mutated, seq->original);
    seq->mutations = 0;

    // Randomly select a number of mutations
    int num_mutations = rand() % (MAX_MUTATIONS + 1);
    
    for (int i = 0; i < num_mutations; i++) {
        int position = rand() % SEQUENCE_LENGTH;
        char original_nucleotide = seq->mutated[position];
        char new_nucleotide;

        // Ensure the new nucleotide is different from the original one
        do {
            new_nucleotide = NUCLEOTIDES[rand() % 4];
        } while (new_nucleotide == original_nucleotide);

        // Perform the mutation
        seq->mutated[position] = new_nucleotide;
        seq->mutations++;
    }
}

void display_sequence(const Sequence *seq) {
    printf("Original sequence: %s\n", seq->original);
    printf("Mutated sequence:  %s\n", seq->mutated);
    printf("Number of mutations: %d\n", seq->mutations);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Sequence seq;

    // Generate a random sequence
    generate_random_sequence(seq.original, SEQUENCE_LENGTH);

    // Mutate the sequence
    mutate_sequence(&seq);

    // Display the results in a Sherlock Holmes style
    printf("Elementary, my dear Watson!\n");
    printf("We have encountered a most bewildering conundrum in the realm of genetics.\n");
    display_sequence(&seq);
    printf("The mysteries of our DNA unravel before us, like clues left by an unseen hand.\n");
    printf("Let us ponder upon this curious case, as we continue our investigation into the very fabric of life itself!\n");

    return 0;
}