//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 10000
#define MAX_READ_LENGTH 100
#define MAX_NUM_READS 100

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

typedef struct {
    char sequence[MAX_READ_LENGTH];
    int length;
} Read;

typedef struct {
    Sequence genome;
    int num_reads;
    Read reads[MAX_NUM_READS];
} Genome;

void generate_random_sequence(char* sequence, int length) {
    for (int i = 0; i < length; i++) {
        sequence[i] = (char) rand() % 4 + 'A';
    }
    sequence[length] = '\0';
}

void generate_random_reads(Genome* genome) {
    for (int i = 0; i < genome->num_reads; i++) {
        int start_pos = rand() % genome->genome.length;
        int length = rand() % MAX_READ_LENGTH + 1;
        if (start_pos + length > genome->genome.length) {
            length = genome->genome.length - start_pos;
        }
        strncpy(genome->reads[i].sequence, genome->genome.sequence + start_pos, length);
        genome->reads[i].length = length;
    }
}

int main() {
    Genome genome;
    srand(time(NULL));
    generate_random_sequence(genome.genome.sequence, MAX_SEQUENCE_LENGTH);
    generate_random_reads(&genome);

    printf("Genome sequence:\n%s\n", genome.genome.sequence);
    for (int i = 0; i < genome.num_reads; i++) {
        printf("Read %d: %s\n", i+1, genome.reads[i].sequence);
    }

    return 0;
}