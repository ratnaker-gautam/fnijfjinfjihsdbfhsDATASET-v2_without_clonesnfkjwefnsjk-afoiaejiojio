//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 10000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
    int sum;
    int thread_id;
} thread_data_t;

void *sum_thread(void *arg) {
    thread_data_t *td = (thread_data_t *) arg;
    int i;
    int sum = 0;

    for (i = td->start; i <= td->end; i++) {
        sum += i;
    }

    td->sum = sum;

    return NULL;
}

int main() {
    int i;
    int num_threads;
    int num_numbers;
    int numbers[MAX_NUMBERS];
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int thread_stack_size = 1024 * 1024; // 1 MB stack size

    srand(time(NULL));

    num_numbers = rand() % MAX_NUMBERS + 1;

    for (i = 0; i < num_numbers; i++) {
        numbers[i] = rand() % 100;
    }

    num_threads = rand() % MAX_THREADS + 1;

    for (i = 0; i < num_threads; i++) {
        thread_data[i].start = i * (num_numbers / num_threads);
        thread_data[i].end = (i + 1) * (num_numbers / num_threads) - 1;
        thread_data[i].thread_id = i;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (i = 0; i < num_threads; i++) {
        total_sum += thread_data[i].sum;
    }

    printf("Total sum of numbers: %d\n", total_sum);

    return 0;
}