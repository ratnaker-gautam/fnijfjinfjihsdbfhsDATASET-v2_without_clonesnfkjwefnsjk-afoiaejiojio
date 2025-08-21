//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t*) arg;
    int i, sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    pthread_exit((void*) sum);
}

int main() {
    int i, j, num_threads = 1;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int total_sum = 0;
    int chunk_size = MAX_SIZE / num_threads;

    srand(time(NULL));

    for (i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunk_size;
        data[i].end = (i == num_threads - 1)? MAX_SIZE - 1 : (i + 1) * chunk_size - 1;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void**) &total_sum);
        total_sum += *(int*) total_sum;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}