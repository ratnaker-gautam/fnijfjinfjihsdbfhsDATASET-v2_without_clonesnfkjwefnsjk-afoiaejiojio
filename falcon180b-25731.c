//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *thread_func(void *arg) {
    int id = *(int *) arg;
    thread_data *data = (thread_data *) malloc(sizeof(thread_data));
    data->id = id;
    data->start = id * (MAX_SIZE / NUM_THREADS);
    data->end = (id + 1) * (MAX_SIZE / NUM_THREADS) - 1;

    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }

    printf("Thread %d calculated sum: %d\n", id, sum);

    free(data);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = rand() % NUM_THREADS;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}