//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

int data[MAX_SIZE];
int sum = 0;
int num_threads;

void *runner(void *arg) {
    int start_index, end_index;
    int i;
    int thread_sum = 0;

    start_index = (int) arg;
    end_index = start_index + MAX_SIZE / num_threads;

    for (i = start_index; i < end_index; i++) {
        data[i] = i;
        thread_sum += data[i];
    }

    sum += thread_sum;

    pthread_exit(NULL);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int thread_id;

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    num_threads = NUM_THREADS;

    for (i = 0; i < num_threads; i++) {
        thread_id = i;
        pthread_create(&threads[i], NULL, runner, (void *) thread_id);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum: %d\n", sum);

    return 0;
}