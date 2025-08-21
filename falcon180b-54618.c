//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 10000000
#define MAX_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int i;

    for (i = data->start; i <= data->end; i++) {
        int sum = 0;
        int j;

        for (j = 1; j <= i; j++) {
            sum += j;
        }

        printf("Thread %d calculated sum of %d is %d\n", data->id, i, sum);
    }

    return NULL;
}

int main() {
    int i, j, num_threads;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int max_thread_sum = 0;

    srand(time(NULL));
    num_threads = rand() % MAX_THREADS + 1;

    for (i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].start = i * MAX_SIZE / num_threads + 1;
        data[i].end = (i + 1) * MAX_SIZE / num_threads;

        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_threads; i++) {
        if (data[i].end - data[i].start + 1 > max_thread_sum) {
            max_thread_sum = data[i].end - data[i].start + 1;
        }
    }

    printf("Maximum sum calculated by a thread: %d\n", max_thread_sum);

    return 0;
}