//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_THREADS 8

typedef struct {
    char *sequence;
    int length;
} Sequence;

typedef struct {
    int id;
    Sequence *sequence;
    int position;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    char *sequence = data->sequence->sequence;
    int length = data->sequence->length;
    int position = data->position;

    for (int i = position; i < length; i++) {
        sequence[i] = toupper(sequence[i]);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int num_threads = rand() % MAX_THREADS + 1;
    printf("Using %d threads...\n", num_threads);

    Sequence *sequence = (Sequence *) malloc(sizeof(Sequence));
    sequence->sequence = (char *) malloc(MAX_SEQUENCE_LENGTH * sizeof(char));
    sequence->length = MAX_SEQUENCE_LENGTH;

    for (int i = 0; i < sequence->length; i++) {
        sequence->sequence[i] = 'A' + rand() % 4;
    }

    pthread_t threads[num_threads];
    ThreadData data[num_threads];

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].sequence = sequence;
        data[i].position = i * (sequence->length / num_threads);

        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sequencing complete!\n");

    free(sequence->sequence);
    free(sequence);

    return 0;
}