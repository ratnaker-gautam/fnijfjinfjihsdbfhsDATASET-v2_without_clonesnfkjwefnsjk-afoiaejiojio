//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SEQUENCE_LENGTH 1000
#define MAX_ALPHABET_SIZE 26
#define MAX_NUM_THREADS 8

typedef struct {
    char *sequence;
    int length;
} Sequence;

typedef struct {
    Sequence *sequences;
    int num_sequences;
    int num_threads;
} Genome;

void generate_random_sequence(char *sequence, int length) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % MAX_ALPHABET_SIZE;
    }
    sequence[length] = '\0';
}

int compare_sequences(const void *a, const void *b) {
    Sequence *seq_a = (Sequence *)a;
    Sequence *seq_b = (Sequence *)b;

    return strcmp(seq_a->sequence, seq_b->sequence);
}

void *thread_sequence_alignment(void *arg) {
    int thread_id = *(int *)arg;
    Genome *genome = (Genome *)malloc(sizeof(Genome));
    genome->num_threads = MAX_NUM_THREADS;
    genome->sequences = (Sequence *)malloc(MAX_NUM_THREADS * sizeof(Sequence));

    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        if (i == thread_id) {
            generate_random_sequence(genome->sequences[i].sequence, MAX_SEQUENCE_LENGTH);
        } else {
            generate_random_sequence(genome->sequences[i].sequence, MAX_SEQUENCE_LENGTH);
        }
        genome->sequences[i].length = strlen(genome->sequences[i].sequence);
    }

    qsort(genome->sequences, MAX_NUM_THREADS, sizeof(Sequence), compare_sequences);

    for (int i = 0; i < MAX_NUM_THREADS; i++) {
        printf("Thread %d aligned sequence: %s\n", thread_id, genome->sequences[i].sequence);
    }

    free(genome->sequences);
    free(genome);

    return NULL;
}

int main() {
    int num_threads = 4;

    pthread_t threads[MAX_NUM_THREADS];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_sequence_alignment, (void *)&i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}