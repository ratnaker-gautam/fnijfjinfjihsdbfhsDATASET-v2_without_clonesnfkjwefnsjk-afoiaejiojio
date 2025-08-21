//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQ_LENGTH 1000
#define NUM_READS 10
#define READ_LENGTH 50

typedef struct {
    char seq[SEQ_LENGTH];
    int start;
    int end;
} Read;

void destroy_dna(char *dna, int start, int end) {
    for (int i = start; i < end; i++) {
        dna[i] = '_';
    }
}

void generate_random_dna(char *dna) {
    for (int i = 0; i < SEQ_LENGTH; i++) {
        dna[i] = (rand() % 4) + 'A';
    }
}

void simulate_sequencing(char *dna) {
    printf("\nSimulating sequencing of DNA:\n");
    printf("%s\n", dna);

    Read reads[NUM_READS];

    for (int i = 0; i < NUM_READS; i++) {
        int start = rand() % (SEQ_LENGTH - READ_LENGTH + 1);
        int end = start + READ_LENGTH;

        generate_random_dna(reads[i].seq);

        strncpy(reads[i].seq, dna + start, READ_LENGTH);

        printf("Read %d: %s\n", i + 1, reads[i].seq);

        // Destroy the sequenced DNA
        destroy_dna(dna, start, end);
    }
}

int main() {
    srand(time(NULL));

    char dna[SEQ_LENGTH];

    generate_random_dna(dna);

    printf("Original DNA:\n%s\n", dna);

    simulate_sequencing(dna);

    return 0;
}