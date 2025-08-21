//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *)arg;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }
    pthread_exit(0);
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    srand(time(NULL));
    int numbers[MAX_NUMBERS];
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    int chunk_size = MAX_NUMBERS / num_threads;
    for (int i = 0; i < num_threads; i++) {
        data[i].start = i * chunk_size;
        if (i == num_threads - 1) {
            data[i].end = MAX_NUMBERS - 1;
        } else {
            data[i].end = (i + 1) * chunk_size - 1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *)&data[i]);
    }

    int total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
        total_sum += data[i].end - data[i].start + 1;
    }

    printf("Total sum: %d\n", total_sum);
    return 0;
}