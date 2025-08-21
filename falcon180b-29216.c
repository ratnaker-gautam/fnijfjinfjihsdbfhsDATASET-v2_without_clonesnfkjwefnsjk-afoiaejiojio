//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_SIZE 100

int data[MAX_SIZE]; // shared data
int num_threads;
pthread_t threads[MAX_THREADS];

void *process_data(void *arg) {
    int i, j, start, end, sum = 0;
    int *data_ptr = (int *) arg;

    start = *data_ptr;
    end = start + MAX_SIZE / num_threads;

    for (i = start; i < end; i++) {
        sum += data[i];
    }

    printf("Thread %d processed data from index %d to %d and the sum is %d\n", pthread_self(), start, end, sum);

    pthread_exit(0);
}

int main() {
    int i, rc, start, end;

    num_threads = MAX_THREADS;

    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = i;
    }

    for (i = 0; i < num_threads; i++) {
        start = i * MAX_SIZE / num_threads;
        end = (i + 1) * MAX_SIZE / num_threads;

        rc = pthread_create(&threads[i], NULL, process_data, &start);
        if (rc) {
            printf("Thread creation failed: %d\n", rc);
            exit(1);
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}