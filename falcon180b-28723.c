//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 8

int global_array[SIZE];

void fill_array(int start, int end) {
    for (int i = start; i <= end; i++) {
        global_array[i] = i;
    }
}

void print_array(int start, int end) {
    for (int i = start; i <= end; i++) {
        printf("%d ", global_array[i]);
    }
    printf("\n");
}

void *thread_function(void *param) {
    int thread_id = *(int *)param;
    int start = thread_id * SIZE / MAX_THREADS;
    int end = (thread_id + 1) * SIZE / MAX_THREADS;

    fill_array(start, end);
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS] = {0};

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_array(0, SIZE - 1);

    return 0;
}