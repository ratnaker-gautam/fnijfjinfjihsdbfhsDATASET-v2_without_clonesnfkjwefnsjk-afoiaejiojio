//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_THREADS 10
#define MAX_NUM_OPERATIONS 1000000

typedef struct {
    int id;
    int start_index;
    int end_index;
} ThreadData;

void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int sum = 0;

    for (int i = start_index; i <= end_index; i++) {
        sum += i;
    }

    printf("Thread %d computed sum of range [%d, %d] = %d\n", data->id, start_index, end_index, sum);

    return NULL;
}

int main() {
    int num_threads = 4;
    int num_operations = MAX_NUM_OPERATIONS / num_threads;
    ThreadData threads[MAX_NUM_THREADS];
    pthread_t threads_ids[MAX_NUM_THREADS];
    int i;

    srand(time(NULL));
    for (i = 0; i < num_threads; i++) {
        int start_index = rand() % MAX_NUM_OPERATIONS;
        int end_index = start_index + num_operations - 1;
        if (i == num_threads - 1) {
            end_index = MAX_NUM_OPERATIONS - 1;
        }

        threads[i].id = i + 1;
        threads[i].start_index = start_index;
        threads[i].end_index = end_index;

        pthread_create(&threads_ids[i], NULL, thread_function, &threads[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads_ids[i], NULL);
    }

    return 0;
}