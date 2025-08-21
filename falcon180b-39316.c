//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26

typedef struct {
    char sequence[MAX_SEQUENCE_LENGTH];
    int length;
} Sequence;

void generate_random_sequence(Sequence *seq) {
    int i;
    for (i = 0; i < MAX_SEQUENCE_LENGTH; i++) {
        seq->sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    seq->length = MAX_SEQUENCE_LENGTH;
}

void print_sequence(Sequence seq) {
    int i;
    for (i = 0; i < seq.length; i++) {
        printf("%c", seq.sequence[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Sequence seq1, seq2;
    generate_random_sequence(&seq1);
    generate_random_sequence(&seq2);
    int score = 0;
    int i, j;
    for (i = 0; i < seq1.length; i++) {
        for (j = 0; j < seq2.length; j++) {
            if (seq1.sequence[i] == seq2.sequence[j]) {
                score++;
                break;
            }
        }
    }
    printf("Sequence 1: ");
    print_sequence(seq1);
    printf("Sequence 2: ");
    print_sequence(seq2);
    printf("Score: %d\n", score);
    return 0;
}