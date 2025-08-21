//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4

typedef struct {
    int id;
    int sum;
} thread_data_t;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int local_sum = 0;
    int i;

    for (i = 0; i < 1000000; i++) {
        local_sum += i;
    }

    thread_data_t *data = (thread_data_t *) malloc(sizeof(thread_data_t));
    data->id = id;
    data->sum = local_sum;

    pthread_exit(data);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t *results[NUM_THREADS];
    int i;
    int total_sum = 0;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        int id = rand() % NUM_THREADS;
        thread_data_t *data = (thread_data_t *) malloc(sizeof(thread_data_t));
        data->id = id;
        data->sum = 0;

        pthread_create(&threads[i], NULL, thread_func, data);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        void *retval;
        pthread_join(threads[i], &retval);
        results[i] = (thread_data_t *) retval;
        total_sum += results[i]->sum;
    }

    printf("Total sum: %d\n", total_sum);

    for (i = 0; i < NUM_THREADS; i++) {
        free(results[i]);
    }

    return 0;
}