//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int arr[MAX_SIZE];

void init_array() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

void sort_array(int start, int end) {
    int i, j, temp;
    for (i = start; i <= end; i++) {
        for (j = i + 1; j <= end; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void *thread_sort(void *arg) {
    int thread_id = *(int *)arg;
    int start = thread_id * MAX_SIZE / MAX_THREADS;
    int end = (thread_id + 1) * MAX_SIZE / MAX_THREADS - 1;
    sort_array(start, end);
}

int main() {
    int i;
    srand(time(NULL));
    init_array();

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_sort, &thread_ids[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}