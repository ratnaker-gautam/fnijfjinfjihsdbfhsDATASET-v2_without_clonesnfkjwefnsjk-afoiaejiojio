//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start_index;
    int end_index;
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int start_index = data->start_index;
    int end_index = data->end_index;
    int i;

    for (i = start_index; i < end_index; i++) {
        int sum = 0;
        int j;

        for (j = 0; j < i; j++) {
            sum += i - j;
        }

        printf("Thread %d calculated sum: %d\n", data->id, sum);
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    int num_threads = 0;
    int max_threads = MAX_THREADS;
    int chunk_size = MAX_SIZE / max_threads;

    srand(time(NULL));

    for (i = 0; i < max_threads; i++) {
        data[i].id = i + 1;
        data[i].start_index = i * chunk_size;
        data[i].end_index = (i == max_threads - 1)? MAX_SIZE - 1 : (i + 1) * chunk_size - 1;

        if (pthread_create(&threads[i], NULL, thread_func, &data[i])!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }

        num_threads++;
    }

    for (i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread %d\n", i + 1);
            exit(1);
        }
    }

    return 0;
}