//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SEQUENCE_LENGTH 1000000

typedef struct {
    char *sequence;
    int length;
} Sequence;

Sequence generate_random_sequence(int length) {
    Sequence result = {0};
    result.length = length;
    result.sequence = malloc(length * sizeof(char));
    if (result.sequence == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for sequence.\n");
        exit(1);
    }
    for (int i = 0; i < length; i++) {
        result.sequence[i] = 'A' + rand() % 4; // A, C, G, or T
    }
    return result;
}

void print_sequence(Sequence sequence) {
    for (int i = 0; i < sequence.length; i++) {
        printf("%c", sequence.sequence[i]);
    }
    printf("\n");
}

void free_sequence(Sequence sequence) {
    free(sequence.sequence);
}

int main() {
    srand(time(NULL));
    int num_sequences = 10;
    int max_sequence_length = 100000;
    int min_sequence_length = 1000;

    printf("Generating %d random DNA sequences...\n", num_sequences);
    for (int i = 0; i < num_sequences; i++) {
        int length = rand() % (max_sequence_length - min_sequence_length + 1) + min_sequence_length;
        Sequence sequence = generate_random_sequence(length);
        printf("Sequence %d: Length %d\n", i + 1, length);
        print_sequence(sequence);
        free_sequence(sequence);
    }

    return 0;
}