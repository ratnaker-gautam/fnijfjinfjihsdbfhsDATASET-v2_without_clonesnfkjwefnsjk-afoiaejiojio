//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = data->start; i < data->end; i++) {
        int sum = 0;
        int j;

        for (j = 1; j <= i; j++) {
            sum += j;
        }

        printf("Thread %d: Sum of first %d natural numbers is %d\n", data->id, i, sum);
    }

    pthread_exit(NULL);
}

int main() {
    int i, j, sum;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = rand() % MAX_SIZE;
        data[i].end = data[i].start + MAX_SIZE / MAX_THREADS;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}