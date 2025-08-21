//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SEQ_LENGTH 1000000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
    char *sequence;
} Sequence;

typedef struct {
    int id;
    Sequence *seq;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int start = data->seq->start;
    int end = data->seq->end;
    char *sequence = data->seq->sequence;

    for (int i = start; i < end; i++) {
        // perform some computation on the sequence here
        printf("Thread %d working on sequence %s\n", data->id, sequence);
    }

    return NULL;
}

int main() {
    Sequence seq;
    seq.start = 0;
    seq.end = MAX_SEQ_LENGTH;
    seq.sequence = (char *) malloc(MAX_SEQ_LENGTH * sizeof(char));

    // initialize sequence with some data here

    ThreadData threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        threads[i].id = i;
        threads[i].seq = &seq;
    }

    pthread_t threads_id[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads_id[i], NULL, thread_func, &threads[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads_id[i], NULL);
    }

    free(seq.sequence);
    return 0;
}