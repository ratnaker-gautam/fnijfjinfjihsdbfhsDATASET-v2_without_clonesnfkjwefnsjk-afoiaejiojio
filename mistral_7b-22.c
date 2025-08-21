//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BASES 4
#define GENELENGTH 100000
#define SEQUENCE_COUNT 5
#define MUTATION_RATE 0.01

typedef struct {
    char base[GENELENGTH + 1];
} Sequence;

void dreamSequence(Sequence* seq) {
    int i;
    char bases[BASES][2] = {"AC", "AT", "GC", "GT"};

    for (i = 0; i < GENELENGTH; i++) {
        seq->base[i] = bases[rand() % BASES][0];
    }
}

void mutateSequence(Sequence* seq) {
    int i, randomIndex;
    double randomNumber;

    randomNumber = (double) rand() / RAND_MAX;

    for (i = 0; i < GENELENGTH; i++) {
        if (randomNumber < MUTATION_RATE) {
            randomIndex = rand() % GENELENGTH;
            seq->base[randomIndex] = (seq->base[randomIndex] == 'A' ? 'T' :
                                      seq->base[randomIndex] == 'T' ? 'A' :
                                      seq->base[randomIndex] == 'C' ? 'G' : 'C');
        }
    }
}

void printSequence(const Sequence* seq) {
    int i;

    for (i = 0; i < GENELENGTH; i++) {
        printf("%c", seq->base[i]);
    }

    printf("\n");
}

int main() {
    Sequence sequences[SEQUENCE_COUNT];
    int i;

    srand(time(NULL));

    for (i = 0; i < SEQUENCE_COUNT; i++) {
        dreamSequence(&sequences[i]);
        printSequence(&sequences[i]);
        mutateSequence(&sequences[i]);
        printSequence(&sequences[i]);
        printf("\n");
    }

    return 0;
}