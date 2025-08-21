//Falcon-180B DATASET v1.0 Category: Data mining ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_DATA_SIZE 10000

typedef struct {
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i, sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    printf("Thread %d computed sum of elements from %d to %d: %d\n",
           pthread_self(), data->start, data->end, sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, sum = 0;
    int data[MAX_DATA_SIZE] = {0};

    srand(time(NULL));

    for (i = 0; i < MAX_DATA_SIZE; i++) {
        data[i] = rand() % 100;
    }

    printf("Data before sorting:\n");
    for (i = 0; i < MAX_DATA_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    for (i = 0; i < NUM_THREADS; i++) {
        thread_data_t *data_ptr = (thread_data_t *) malloc(sizeof(thread_data_t));
        data_ptr->start = i * (MAX_DATA_SIZE / NUM_THREADS);
        data_ptr->end = (i + 1) * (MAX_DATA_SIZE / NUM_THREADS) - 1;
        if (i == NUM_THREADS - 1) {
            data_ptr->end = MAX_DATA_SIZE - 1;
        }

        pthread_create(&threads[i], NULL, thread_func, data_ptr);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Data after sorting:\n");
    for (i = 0; i < MAX_DATA_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}