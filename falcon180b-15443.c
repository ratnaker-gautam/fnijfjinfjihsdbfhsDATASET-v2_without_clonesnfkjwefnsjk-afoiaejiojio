//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQUENCE_LENGTH 1000
#define ALPHABET_SIZE 4
#define NUM_THREADS 4

typedef struct {
    char *sequence;
    int length;
} Sequence;

Sequence *generateRandomSequence(int length) {
    Sequence *sequence = malloc(sizeof(Sequence));
    sequence->length = length;
    sequence->sequence = malloc(sizeof(char) * length);

    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        sequence->sequence[i] = rand() % ALPHABET_SIZE + 'A';
    }

    return sequence;
}

void printSequence(Sequence *sequence) {
    for (int i = 0; i < sequence->length; i++) {
        printf("%c", sequence->sequence[i]);
    }
    printf("\n");
}

void *threadFunction(void *arg) {
    Sequence *sequence = arg;
    int startIndex = 0;
    int endIndex = sequence->length / NUM_THREADS;

    for (int i = startIndex; i < endIndex; i++) {
        sequence->sequence[i] = rand() % ALPHABET_SIZE + 'A';
    }

    pthread_exit(0);
}

int main() {
    int sequenceLength = 100;
    Sequence *sequence = generateRandomSequence(sequenceLength);
    printf("Original sequence:\n");
    printSequence(sequence);

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunction, sequence);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Modified sequence:\n");
    printSequence(sequence);

    free(sequence->sequence);
    free(sequence);

    return 0;
}