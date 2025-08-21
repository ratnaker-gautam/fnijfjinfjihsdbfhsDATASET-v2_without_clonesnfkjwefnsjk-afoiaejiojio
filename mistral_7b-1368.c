//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LENGTH 1000
#define ALPHABET_SIZE 4
#define NUM_SEQUENCES 10

typedef struct {
    char sequence[LENGTH + 1];
    int adenine;
    int thymine;
    int guanine;
    int cytosine;
} Sequence;

void generate_sequence(Sequence* sequence) {
    int i;
    for (i = 0; i < LENGTH; i++) {
        sequence->sequence[i] = rand() % ALPHABET_SIZE + 'A';
    }
    sequence->sequence[LENGTH] = '\0';
}

void count_bases(Sequence* sequence) {
    int i;
    sequence->adenine = 0;
    sequence->thymine = 0;
    sequence->guanine = 0;
    sequence->cytosine = 0;

    for (i = 0; i < LENGTH; i++) {
        switch (sequence->sequence[i]) {
            case 'A':
                sequence->adenine++;
                break;
            case 'T':
                sequence->thymine++;
                break;
            case 'G':
                sequence->guanine++;
                break;
            case 'C':
                sequence->cytosine++;
                break;
        }
    }
}

int main() {
    Sequence sequences[NUM_SEQUENCES];
    int i;
    srand(time(NULL));

    printf("Genome Sequencing Simulator - Synchronous Style\n");
    printf("-----------------------------------------------\n");

    for (i = 0; i < NUM_SEQUENCES; i++) {
        generate_sequence(&sequences[i]);
        count_bases(&sequences[i]);

        printf("\nSequence %d:\n", i + 1);
        printf("Sequence: %s\n", sequences[i].sequence);
        printf("Base Composition:\n");
        printf("Adenine: %d\n", sequences[i].adenine);
        printf("Thymine: %d\n", sequences[i].thymine);
        printf("Guanine: %d\n", sequences[i].guanine);
        printf("Cytosine: %d\n", sequences[i].cytosine);
        printf("Total: %d\n\n", sequences[i].adenine + sequences[i].thymine + sequences[i].guanine + sequences[i].cytosine);
    }

    return 0;
}