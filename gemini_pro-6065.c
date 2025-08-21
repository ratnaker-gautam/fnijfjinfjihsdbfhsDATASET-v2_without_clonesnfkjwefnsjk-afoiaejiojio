//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS    5

typedef struct thread_data {
    int thread_id;
    int sum;
} thread_data_t;

void *thread_routine(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    for (int i = 0; i <= data->thread_id * 100000; i++) {
        data->sum++;
    }

    pthread_exit(NULL);
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].sum = 0;

        if (pthread_create(&threads[i], NULL, thread_routine, &thread_data[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            exit(EXIT_FAILURE);
        }
    }

    int total_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++) {
        total_sum += thread_data[i].sum;
    }

    printf("Total sum: %d\n", total_sum);

    return EXIT_SUCCESS;
}