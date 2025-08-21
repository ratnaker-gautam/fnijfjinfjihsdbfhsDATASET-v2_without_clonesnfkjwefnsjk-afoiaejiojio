//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_READ_LENGTH 100
#define NUM_READS 1000

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    char name[50];
    Sequence sequence;
} Read;

void generate_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = (char) rand() % 4 + 'A';
    }
    sequence[length] = '\0';
}

void generate_reads(Read reads[], int num_reads) {
    for (int i = 0; i < num_reads; i++) {
        generate_sequence(reads[i].sequence.sequence, rand() % MAX_READ_LENGTH + 1);
        reads[i].sequence.length = strlen(reads[i].sequence.sequence);
        sprintf(reads[i].name, "read_%d", i);
    }
}

int main() {
    srand(time(NULL));

    Sequence genome;
    generate_sequence(genome.sequence, MAX_SEQUENCE_LENGTH);
    genome.length = strlen(genome.sequence);

    Read reads[NUM_READS];
    generate_reads(reads, NUM_READS);

    printf("Genome sequence:\n%s\n", genome.sequence);

    for (int i = 0; i < NUM_READS; i++) {
        printf("Read %s:\n%s\n", reads[i].name, reads[i].sequence.sequence);
    }

    return 0;
}