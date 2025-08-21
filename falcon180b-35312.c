//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SEQ_LENGTH 100000
#define MAX_NUM_SEQ 1000
#define MAX_NUM_THREADS 16

typedef struct {
    char *sequence;
    int length;
} Sequence;

Sequence *sequences;
int num_sequences;
int num_threads;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int start_pos = thread_id * (MAX_SEQ_LENGTH / num_threads);
    int end_pos = (thread_id == num_threads - 1)? MAX_SEQ_LENGTH : (thread_id + 1) * (MAX_SEQ_LENGTH / num_threads);

    for (int i = start_pos; i < end_pos; i++) {
        sequences[thread_id].sequence[i] = rand() % 4 + 'A';
    }
}

int main() {
    srand(time(NULL));

    printf("Enter the number of sequences to generate: ");
    scanf("%d", &num_sequences);

    printf("Enter the number of threads to use: ");
    scanf("%d", &num_threads);

    sequences = malloc(num_sequences * sizeof(Sequence));

    for (int i = 0; i < num_sequences; i++) {
        sequences[i].sequence = malloc(MAX_SEQ_LENGTH * sizeof(char));
        sequences[i].length = MAX_SEQ_LENGTH;
    }

    int *thread_ids = malloc(num_threads * sizeof(int));
    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
    }

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_sequences; i++) {
        printf("Sequence %d:\n%s\n", i, sequences[i].sequence);
    }

    return 0;
}