//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i;
    for (i = data->start; i <= data->end; i++) {
        int sum = 0;
        int j;
        for (j = 1; j <= i; j++) {
            sum += j;
        }
        printf("Thread %d calculated the sum of numbers from 1 to %d is %d\n", data->id, i, sum);
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int num_threads = 0;
    int max_threads = MAX_THREADS;

    srand(time(NULL));

    for (i = 0; i < max_threads; i++) {
        data[i].id = i + 1;
        data[i].start = rand() % MAX_SIZE + 1;
        data[i].end = data[i].start + rand() % (MAX_SIZE - data[i].start) + 1;
        pthread_create(&threads[i], NULL, runner, &data[i]);
        num_threads++;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}