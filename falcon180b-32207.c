//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int sum = 0;
    int i;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    return (void *) sum;
}

int main() {
    int i, j, num_threads;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];
    void *result;
    unsigned int seed;
    clock_t start_time, end_time;

    srand(time(NULL));
    seed = rand();

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    printf("Enter the size of the array: ");
    scanf("%d", &i);

    int arr[i];

    for (j = 0; j < i; j++) {
        arr[j] = rand() % 100;
    }

    start_time = clock();

    for (j = 0; j < num_threads; j++) {
        data[j].id = j + 1;
        data[j].start = j * (i / num_threads) + 1;
        data[j].end = (j == num_threads - 1)? i : j * (i / num_threads) + 1;
    }

    for (j = 0; j < num_threads; j++) {
        pthread_create(&threads[j], NULL, runner, &data[j]);
    }

    for (j = 0; j < num_threads; j++) {
        pthread_join(threads[j], &result);
        printf("Thread %d calculated the sum of %d to %d as %d\n", data[j].id, data[j].start, data[j].end, *(int *) result);
    }

    end_time = clock();

    printf("Total time taken: %f seconds\n", (double) (end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}