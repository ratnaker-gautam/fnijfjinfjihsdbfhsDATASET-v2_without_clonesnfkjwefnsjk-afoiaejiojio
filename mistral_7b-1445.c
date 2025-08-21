//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES 4
#define SEQ_LENGTH 100
#define NUM_READS 10
#define READ_LENGTH 50

typedef struct {
    int id;
    char sequence[READ_LENGTH + 1];
} Read;

void generate_sequence(char *seq) {
    int i;
    for (i = 0; i < SEQ_LENGTH; i++) {
        seq[i] = (char)('A' + rand() % BASES);
    }
    seq[SEQ_LENGTH] = '\0';
}

void read_sequencing_data(Read *reads) {
    int i;
    for (i = 0; i < NUM_READS; i++) {
        reads[i].id = i + 1;
        generate_sequence(reads[i].sequence);
    }
}

void simulate_genome_sequencing(Read *reads) {
    int i, j, k;
    char reference[SEQ_LENGTH + 1];
    generate_sequence(reference);

    printf("\nReference Sequence:\n");
    printf("%s\n", reference);

    for (i = 0; i < NUM_READS; i++) {
        printf("\nRead %d:\n", reads[i].id);
        printf("%s\n", reads[i].sequence);

        int mismatches = 0;
        for (j = 0, k = 0; j < SEQ_LENGTH && k < READ_LENGTH; j++, k++) {
            if (reference[j] != reads[i].sequence[k]) {
                mismatches++;
            }
        }

        printf("Mismatches: %d\n", mismatches);
    }
}

int main() {
    srand(time(NULL));

    Read reads[NUM_READS];

    printf("Simulating Genome Sequencing...\n");

    read_sequencing_data(reads);
    simulate_genome_sequencing(reads);

    return 0;
}