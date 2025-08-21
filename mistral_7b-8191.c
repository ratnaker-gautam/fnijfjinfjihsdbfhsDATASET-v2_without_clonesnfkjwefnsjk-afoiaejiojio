//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES 4
#define LENGTH 1000
#define READ_LEN 50
#define NUM_READS 20

typedef struct read {
    char bases[READ_LEN];
    int start, end;
} read;

typedef struct genome {
    char bases[LENGTH];
    read reads[NUM_READS];
} genome;

void init_genome(genome* genome) {
    int i;
    for (i = 0; i < LENGTH; i++) genome->bases[i] = 'A';
    for (i = 0; i < NUM_READS; i++) {
        genome->reads[i].start = rand() % (LENGTH - READ_LEN) + 1;
        genome->reads[i].end = genome->reads[i].start + READ_LEN;
        memset(genome->reads[i].bases, 'N', READ_LEN);
    }
}

void simulate_sequencing(genome* genome) {
    int i, j, k, base;
    for (i = 0; i < NUM_READS; i++) {
        for (j = genome->reads[i].start - 1, k = 0; j <= genome->reads[i].end; j++, k++) {
            base = genome->bases[j] % BASES;
            genome->reads[i].bases[k] = base + '0';
        }
        genome->reads[i].bases[k] = '\0';
    }
}

void print_genome(genome* genome) {
    int i;
    printf("Genome:\n");
    for (i = 0; i < LENGTH; i++) printf("%c", genome->bases[i]);
    printf("\n");

    printf("\nReads:\n");
    for (i = 0; i < NUM_READS; i++) {
        printf("Start: %d, End: %d, Sequence: %s\n", genome->reads[i].start, genome->reads[i].end, genome->reads[i].bases);
    }
}

int main() {
    genome genome;
    init_genome(&genome);
    simulate_sequencing(&genome);
    print_genome(&genome);
    return 0;
}