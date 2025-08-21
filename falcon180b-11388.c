//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *arg) {
    thread_data *data = arg;
    int start = data->start;
    int end = data->end;
    int id = data->id;

    for (int i = start; i < end; i++) {
        int sum = 0;
        for (int j = 1; j <= i; j++) {
            sum += j;
        }
        printf("Thread %d computed sum %d\n", id, sum);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int num_threads = atoi(argv[1]);
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < num_threads; i++) {
        data[i].id = i;
        data[i].start = i * MAX_SIZE / num_threads;
        data[i].end = (i + 1) * MAX_SIZE / num_threads;
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}