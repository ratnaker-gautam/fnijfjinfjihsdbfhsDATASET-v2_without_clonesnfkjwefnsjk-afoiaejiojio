//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    int sum = 0;
    for (int i = start; i <= end; i++) {
        sum += i;
    }

    printf("Thread %d computed sum from %d to %d: %d\n", id, start, end, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].start = rand() % 1000000;
        data[i].end = data[i].start + 100000;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}