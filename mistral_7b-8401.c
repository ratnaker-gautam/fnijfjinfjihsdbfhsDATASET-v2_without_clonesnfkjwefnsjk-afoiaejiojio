//MISTRAL-7B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_READ_LENGTH 50
#define NUM_READS 10
#define GENome_SIZE 100000
#define ALPHABET_SIZE 4

typedef struct Read {
    char sequence[MAX_READ_LENGTH + 1];
    int length;
} Read;

void SequencingSimulation(char *genome) {
    Read reads[NUM_READS];
    int i, j, k, l, m, n;
    char current_base, previous_base;

    for (i = 0; i < NUM_READS; ++i) {
        reads[i].length = rand() % (MAX_READ_LENGTH + 1);
        for (j = 0; j < reads[i].length; ++j) {
            reads[i].sequence[j] = 'A' + rand() % ALPHABET_SIZE;
        }
        reads[i].sequence[reads[i].length] = '\0';
    }

    printf("Simulated genome:\n%s\n", genome);

    printf("\nSequencing reads:\n");
    for (i = 0; i < NUM_READS; ++i) {
        printf("Read %d:\n%s\n", i + 1, reads[i].sequence);

        current_base = reads[i].sequence[0];
        previous_base = current_base;

        for (j = 0; j < reads[i].length - 1; ++j) {
            for (k = j + 1; k < reads[i].length; ++k) {
                if (reads[i].sequence[j] != reads[i].sequence[k]) {
                    if (isalpha(reads[i].sequence[j]) && isalpha(reads[i].sequence[k])) {
                        printf("\tMismatch at positions %d and %d. Sequence: %s\n", j + 1, k + 1, reads[i].sequence);
                        break;
                    }
                    if (k - j < 3) {
                        printf("\tShort insertion or deletion at positions %d and %d. Sequence: %s\n", j + 1, k + 1, reads[i].sequence);
                        break;
                    }
                    current_base = reads[i].sequence[k];
                    if (previous_base == current_base) {
                        printf("\tLong homopolymer run at positions %d and %d. Sequence: %s\n", j + 1, k + 1, reads[i].sequence);
                        break;
                    }
                    previous_base = current_base;
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <genome>\n", argv[0]);
        return 1;
    }

    char *genome = argv[1];

    SequencingSimulation(genome);

    return 0;
}