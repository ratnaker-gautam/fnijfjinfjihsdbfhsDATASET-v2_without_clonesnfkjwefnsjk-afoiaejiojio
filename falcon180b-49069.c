//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DNA_SEQUENCE_LENGTH 1000
#define MAX_DNA_BASE_TYPES 4

typedef struct {
    char dna_sequence[MAX_DNA_SEQUENCE_LENGTH];
    int dna_sequence_length;
} DNA;

DNA generate_random_dna(int length) {
    DNA dna;
    dna.dna_sequence_length = length;

    srand(time(NULL));

    for (int i = 0; i < length; i++) {
        int rand_base = rand() % MAX_DNA_BASE_TYPES;
        switch (rand_base) {
            case 0:
                dna.dna_sequence[i] = 'A';
                break;
            case 1:
                dna.dna_sequence[i] = 'C';
                break;
            case 2:
                dna.dna_sequence[i] = 'G';
                break;
            case 3:
                dna.dna_sequence[i] = 'T';
                break;
        }
    }

    dna.dna_sequence[dna.dna_sequence_length] = '\0';

    return dna;
}

void print_dna(DNA dna) {
    printf("DNA sequence: %s\n", dna.dna_sequence);
}

int main() {
    int length = rand() % MAX_DNA_SEQUENCE_LENGTH + 1;
    DNA dna = generate_random_dna(length);
    print_dna(dna);

    return 0;
}