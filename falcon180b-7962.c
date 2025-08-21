//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int start;
    int end;
} thread_data_t;

void *sum_thread(void *arg) {
    int i, sum = 0;
    thread_data_t *data = (thread_data_t *)arg;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    return (void *)sum;
}

int main() {
    int i, num_threads = NUM_THREADS, thread_id;
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int sum = 0;
    long int start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].start = rand() % MAX_SIZE;
        data[i].end = data[i].start + MAX_SIZE / NUM_THREADS;
    }

    start_time = clock();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *)&data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], (void **)&thread_id);
        sum += (int)thread_id;
    }

    end_time = clock();

    printf("Sum: %d\n", sum);
    printf("Time taken: %ld ms\n", (end_time - start_time) * 1000 / CLOCKS_PER_SEC);

    return 0;
}