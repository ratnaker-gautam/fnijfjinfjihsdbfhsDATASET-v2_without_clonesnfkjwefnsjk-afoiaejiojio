//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE 4096

typedef struct {
    int index;
    int count;
} thread_data_t;

void *runner(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int n1 = 0, n2 = 1, nextTerm = 0;

    for (int i = data->index; i < 50; i++) {
        if (i == 0)
            printf("%d ", 0);
        else if (i == 1)
            printf("%d ", 1);
        else {
            nextTerm = n1 + n2;
            n1 = n2;
            n2 = nextTerm;
            printf("%d ", nextTerm);
        }

        data->count++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    int count = 0;
    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].index = count;
        data[i].count = 0;
        count += 50;

        pthread_create(&threads[i], NULL, runner, (void *)&data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}