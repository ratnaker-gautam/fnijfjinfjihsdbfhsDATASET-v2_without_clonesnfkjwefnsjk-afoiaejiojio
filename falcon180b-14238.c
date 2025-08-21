//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define MAX_THREADS 4

int shared_array[SIZE];
pthread_mutex_t mutex;

void *runner(void *param) {
    int id = *(int *) param;
    int start = id * SIZE / MAX_THREADS;
    int end = (id + 1) * SIZE / MAX_THREADS;

    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&mutex);
        shared_array[i] = i;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int ids[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        ids[i] = rand() % SIZE;
    }

    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);

    for (int i = 0; i < SIZE; i++) {
        if (shared_array[i]!= i) {
            printf("Error: shared_array[%d] = %d\n", i, shared_array[i]);
            return 1;
        }
    }

    printf("Success!\n");
    return 0;
}