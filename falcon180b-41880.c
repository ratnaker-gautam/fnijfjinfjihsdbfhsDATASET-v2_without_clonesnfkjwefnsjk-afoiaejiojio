//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 4

struct data {
    int id;
    int value;
};

struct data *data_array;
pthread_t threads[MAX_THREADS];
int num_threads;

void *thread_func(void *param) {
    int start = ((int) param) * SIZE / num_threads;
    int end = (((int) param) + 1) * SIZE / num_threads;

    for (int i = start; i < end; i++) {
        data_array[i].value += data_array[i].id;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    num_threads = MAX_THREADS;
    data_array = (struct data *) malloc(SIZE * sizeof(struct data));

    for (int i = 0; i < SIZE; i++) {
        data_array[i].id = rand() % 100000;
        data_array[i].value = 0;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < SIZE; i++) {
        printf("%d %d\n", data_array[i].id, data_array[i].value);
    }

    free(data_array);
    return 0;
}