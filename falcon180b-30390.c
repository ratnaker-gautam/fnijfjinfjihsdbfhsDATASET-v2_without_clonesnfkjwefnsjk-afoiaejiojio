//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_NUMBERS 100000

typedef struct {
    int start;
    int end;
} thread_data;

void *thread_func(void *arg) {
    int i;
    thread_data *data = (thread_data *) arg;

    for (i = data->start; i <= data->end; i++) {
        printf("%d ", i);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_count = 0;
    int numbers[MAX_NUMBERS];
    int i, j, num;

    // Initialize random seed
    srand(time(NULL));

    // Fill array with random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        num = rand() % 100;
        numbers[i] = num;
    }

    // Sort the array
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (j = i + 1; j < MAX_NUMBERS; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Create threads to print the numbers
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data data;
        data.start = i * (MAX_NUMBERS / MAX_THREADS);
        data.end = (i == MAX_THREADS - 1)? MAX_NUMBERS - 1 : (i + 1) * (MAX_NUMBERS / MAX_THREADS) - 1;
        pthread_create(&threads[thread_count], NULL, thread_func, &data);
        thread_count++;
    }

    // Join threads
    for (i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}