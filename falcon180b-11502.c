//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SEQUENCE_LENGTH 1000000
#define MAX_THREADS 4

typedef struct {
    char *sequence;
    int length;
} Sequence;

typedef struct {
    Sequence *sequences;
    int num_sequences;
    int *results;
} Task;

void *worker(void *arg) {
    Task *task = arg;
    int i, j, k, l;
    int *result = task->results;

    for (i = 0; i < task->num_sequences; i++) {
        Sequence *sequence = task->sequences + i;
        for (j = 0; j < sequence->length - 3; j++) {
            for (k = j + 1; k < sequence->length - 2; k++) {
                for (l = k + 1; l < sequence->length - 1; l++) {
                    if (sequence->sequence[j] == 'A' &&
                        sequence->sequence[k] == 'T' &&
                        sequence->sequence[l] == 'G' &&
                        sequence->sequence[l + 1] == 'T') {
                        result[i]++;
                    }
                }
            }
        }
    }

    return NULL;
}

int main() {
    int num_sequences, num_threads;
    Sequence *sequences;
    Task *task;
    pthread_t threads[MAX_THREADS];
    int i, j, results[MAX_SEQUENCE_LENGTH];

    printf("Enter the number of sequences: ");
    scanf("%d", &num_sequences);

    sequences = malloc(num_sequences * sizeof(Sequence));

    for (i = 0; i < num_sequences; i++) {
        sequences[i].sequence = malloc(MAX_SEQUENCE_LENGTH * sizeof(char));
        printf("Enter sequence %d: ", i + 1);
        scanf("%s", sequences[i].sequence);
        sequences[i].length = strlen(sequences[i].sequence);
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    task = malloc(sizeof(Task));
    task->sequences = sequences;
    task->num_sequences = num_sequences;
    task->results = results;

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, worker, task);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_sequences; i++) {
        printf("Sequence %d: %d\n", i + 1, results[i]);
    }

    for (i = 0; i < num_sequences; i++) {
        free(sequences[i].sequence);
    }
    free(sequences);
    free(task);

    return 0;
}