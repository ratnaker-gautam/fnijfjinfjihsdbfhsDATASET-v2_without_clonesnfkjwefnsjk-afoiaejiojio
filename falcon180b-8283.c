//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define MAX_NUMBERS 10000

int numbers[MAX_NUMBERS];
int num_threads;

void *thread_func(void *param) {
    int i, j, k, l;
    int start, end;
    int sum = 0;

    start = (int)param;
    end = start + (MAX_NUMBERS / num_threads);

    for (i = start; i < end; i++) {
        for (j = i + 1; j < end; j++) {
            for (k = j + 1; k < end; k++) {
                for (l = k + 1; l < end; l++) {
                    sum += numbers[i] ^ numbers[j] ^ numbers[k] ^ numbers[l];
                }
            }
        }
    }

    return (void *)sum;
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    void *thread_returns[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 256;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **)&thread_returns[i]);
        printf("Thread %d returned %d\n", thread_ids[i], *(int *)thread_returns[i]);
    }

    return 0;
}