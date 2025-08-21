//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_N 1000000
#define MAX_THREADS 4

int numbers[MAX_N];
int results[MAX_THREADS];
pthread_t threads[MAX_THREADS];

void *thread_func(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_N / MAX_THREADS;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += numbers[i];
    }

    results[*(int *) arg - 1] = sum;

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_N; i++) {
        numbers[i] = rand() % 100;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (int i = 0; i < MAX_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}