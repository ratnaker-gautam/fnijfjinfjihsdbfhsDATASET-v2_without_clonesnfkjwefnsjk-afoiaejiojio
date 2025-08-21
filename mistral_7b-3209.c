//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEQ_LENGTH 100
#define BASES 4

typedef struct {
    char base;
    int count;
} base_t;

void random_dna_sequence(char *seq) {
    int i;
    for (i = 0; i < SEQ_LENGTH; i++) {
        seq[i] = BASES > rand() % BASES ? 'A' + rand() % 3 : 'T' + rand() % 3;
    }
    seq[i] = '\0';
}

void count_bases(char *seq, base_t *bases) {
    int i;
    for (i = 0; i < SEQ_LENGTH; i++) {
        switch (seq[i]) {
            case 'A': bases[0].count++; break;
            case 'C': bases[1].count++; break;
            case 'G': bases[2].count++; break;
            case 'T': bases[3].count++; break;
            default: printf("Invalid base encountered.\n"); exit(EXIT_FAILURE);
        }
    }
}

int main() {
    srand(time(NULL));
    char seq[SEQ_LENGTH + 1];
    base_t bases[BASES];
    memset(bases, 0, sizeof(base_t) * BASES);

    while (1) {
        printf("\nRandom DNA sequence: ");
        random_dna_sequence(seq);
        printf("%s\n", seq);

        printf("\nBase composition:\n");
        count_bases(seq, bases);
        printf("A: %d\n", bases[0].count);
        printf("C: %d\n", bases[1].count);
        printf("G: %d\n", bases[2].count);
        printf("T: %d\n", bases[3].count);

        int choice;
        printf("\nDo you want to generate another sequence? (1)Yes or (0)No: ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
    }

    return 0;
}