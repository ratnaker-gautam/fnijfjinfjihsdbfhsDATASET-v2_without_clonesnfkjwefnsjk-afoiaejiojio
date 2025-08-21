//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000
#define MAX_THREADS 16

int arr[SIZE];
int res[MAX_THREADS];
pthread_t threads[MAX_THREADS];
pthread_mutex_t mutex;

void *sum_array(void *arg) {
    int start = *(int *) arg;
    int end = start + SIZE / MAX_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += arr[i];
    }

    res[*(int *) arg] = sum;
    pthread_exit(0);
}

int main() {
    srand(time(0));

    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_array, (void *) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        total_sum += res[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}