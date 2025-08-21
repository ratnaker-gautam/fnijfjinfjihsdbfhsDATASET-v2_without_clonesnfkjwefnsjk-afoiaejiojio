//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCES 100
#define MAX_LENGTH 1000

typedef struct {
    int id;
    char sequence[MAX_LENGTH];
    int length;
} Sequence;

Sequence sequences[MAX_SEQUENCES];
int num_sequences = 0;

int main() {
    srand(time(NULL));

    // Generate random sequences
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        Sequence sequence = {i, "", 0};
        int length = rand() % MAX_LENGTH + 1;
        for (int j = 0; j < length; j++) {
            char base = rand() % 4;
            if (base == 0) {
                sequence.sequence[j] = 'A';
            } else if (base == 1) {
                sequence.sequence[j] = 'C';
            } else if (base == 2) {
                sequence.sequence[j] = 'G';
            } else {
                sequence.sequence[j] = 'T';
            }
        }
        sequence.length = length;
        sequences[num_sequences++] = sequence;
    }

    // Print sequences
    printf("Sequences:\n");
    for (int i = 0; i < num_sequences; i++) {
        printf("Sequence %d: %s\n", i, sequences[i].sequence);
    }

    // Perform alignment
    for (int i = 0; i < num_sequences; i++) {
        for (int j = i + 1; j < num_sequences; j++) {
            int score = 0;
            int gaps = 0;
            for (int k = 0; k < sequences[i].length && k < sequences[j].length; k++) {
                if (sequences[i].sequence[k] == sequences[j].sequence[k]) {
                    score++;
                } else {
                    score--;
                }
            }
            printf("Alignment of sequences %d and %d:\n", i, j);
            for (int k = 0; k < sequences[i].length; k++) {
                if (sequences[j].sequence[k] == '-') {
                    printf("-");
                } else {
                    printf("%c", sequences[j].sequence[k]);
                }
            }
            printf("\nScore: %d\n", score);
            printf("Gaps: %d\n\n", gaps);
        }
    }

    return 0;
}