//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define MAX_NUMBERS 50

int numbers[MAX_NUMBERS];
int nextIndex = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void generateFibonacci(int start, int end) {
    int i, j;
    for (i = start; i <= end; i++) {
        pthread_mutex_lock(&lock);
        if (nextIndex >= MAX_NUMBERS) {
            pthread_mutex_unlock(&lock);
            break;
        }
        numbers[nextIndex++] = i;
        pthread_mutex_unlock(&lock);
    }
}

void *threadFunc(void *arg) {
    int threadNum = (int) arg;
    int start = threadNum * MAX_NUMBERS / NUM_THREADS;
    int end = (threadNum + 1) * MAX_NUMBERS / NUM_THREADS;
    generateFibonacci(start, end);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i;
    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, threadFunc, (void *) i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Fibonacci sequence:\n");
    for (i = 0; i < nextIndex; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    return 0;
}