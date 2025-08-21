//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_NUM_SEQUENCES 100

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int num_bases;
} Sequence;

void generate_random_sequence(Sequence* sequence) {
    int i;
    for (i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        sequence->sequence[i] = 'A' + rand() % 4;
    }
    sequence->num_bases = i;
}

int compare_sequences(Sequence* seq1, Sequence* seq2) {
    int i;
    for (i = 0; i < seq1->num_bases; i++) {
        if (seq1->sequence[i]!= seq2->sequence[i]) {
            return 0;
        }
    }
    return 1;
}

void print_sequence(Sequence* sequence) {
    int i;
    for (i = 0; i < sequence->num_bases; i++) {
        printf("%c", sequence->sequence[i]);
    }
    printf("\n");
}

int main() {
    int i, j;
    Sequence sequences[MAX_NUM_SEQUENCES];

    // Generate random sequences
    srand(time(NULL));
    for (i = 0; i < MAX_NUM_SEQUENCES; i++) {
        generate_random_sequence(&sequences[i]);
    }

    // Sort sequences in lexicographic order
    for (i = 0; i < MAX_NUM_SEQUENCES - 1; i++) {
        for (j = i + 1; j < MAX_NUM_SEQUENCES; j++) {
            if (!compare_sequences(&sequences[i], &sequences[j])) {
                Sequence temp = sequences[i];
                sequences[i] = sequences[j];
                sequences[j] = temp;
            }
        }
    }

    // Print sorted sequences
    for (i = 0; i < MAX_NUM_SEQUENCES; i++) {
        print_sequence(&sequences[i]);
    }

    return 0;
}