//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SIZE 10000
#define MAX_THREADS 4
#define MAX_ITERATIONS 1000000

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int start = data->start;
    int end = data->end;
    int sum = 0;

    for (int i = start; i <= end; i++) {
        sum += i;
    }

    pthread_exit(NULL);
}

int main() {
    int size = MAX_SIZE;
    int num_threads = MAX_THREADS;
    int iterations = MAX_ITERATIONS;

    int *array = (int *) malloc(size * sizeof(int));

    if (array == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    pthread_t threads[num_threads];

    int chunk_size = size / num_threads;

    for (int i = 0; i < num_threads; i++) {
        ThreadData data;
        data.id = i;
        data.start = i * chunk_size;
        data.end = (i == num_threads - 1)? size : (i + 1) * chunk_size;

        pthread_create(&threads[i], NULL, runner, &data);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    free(array);

    return 0;
}