//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SEQ_LENGTH 100
#define ALPHABET_SIZE 4

typedef struct {
    char base;
    int count;
} BaseComposition;

void generate_dna_sequence(char *sequence) {
    int base_index;
    srand(time(NULL));

    for (int i = 0; i < SEQ_LENGTH; i++) {
        base_index = rand() % ALPHABET_SIZE;
        sequence[i] = "ACGT"[base_index];
    }
    sequence[SEQ_LENGTH] = '\0';
}

void print_base_composition(BaseComposition *composition) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c : %d\n", "ACGT"[i], composition[i].count);
    }
}

int main() {
    char dna_sequence[SEQ_LENGTH + 1];
    BaseComposition base_composition[ALPHABET_SIZE];

    generate_dna_sequence(dna_sequence);

    printf("Generated DNA sequence : %s\n", dna_sequence);

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        base_composition[i].base = "ACGT"[i];
        base_composition[i].count = 0;
    }

    for (int i = 0; i < SEQ_LENGTH; i++) {
        base_composition["ACGT"[dna_sequence[i] - 'A']].count++;
    }

    printf("\nBase Composition : \n");
    print_base_composition(base_composition);

    return 0;
}