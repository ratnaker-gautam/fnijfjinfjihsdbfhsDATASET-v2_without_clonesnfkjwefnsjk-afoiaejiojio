//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUCLEOTIDES 4
#define LENGTH 10000
#define BASES "ACGT"
#define NUM_READS 5

typedef struct {
    char base;
    int count;
} nucleotide;

void generate_random_read(char *read) {
    int i;
    for (i = 0; i < LENGTH; i++) {
        read[i] = BASES[rand() % NUCLEOTIDES];
    }
    read[LENGTH] = '\0';
}

void sequencing_machine(char *read) {
    int i, j, k;
    nucleotide bases[NUCLEOTIDES];

    memset(bases, 0, sizeof(nucleotide) * NUCLEOTIDES);

    for (i = 0; i < LENGTH; i++) {
        for (j = 0; j < NUCLEOTIDES; j++) {
            if (read[i] == BASES[j]) {
                bases[j].count++;
                break;
            }
        }
    }

    printf("Read %d: ", (int)(rand() % NUM_READS + 1));
    for (i = 0; i < NUCLEOTIDES; i++) {
        for (j = 0; j < bases[i].count; j++) {
            putchar(BASES[i]);
        }
    }
    putchar('\n');
}

int main() {
    int i, j;
    char reads[NUM_READS][LENGTH];

    srand(time(NULL));

    for (i = 0; i < NUM_READS; i++) {
        generate_random_read(reads[i]);
        sequencing_machine(reads[i]);
    }

    return 0;
}