//Falcon-180B DATASET v1.0 Category: Memory management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ALLOC 1000

typedef struct {
    int id;
    int allocated;
    int freed;
} thread_data;

void *thread_func(void *arg) {
    thread_data *data = (thread_data *) arg;
    int i;

    for (i = 0; i < MAX_ALLOC; i++) {
        int *ptr = (int *) malloc(sizeof(int));
        if (ptr == NULL) {
            printf("Thread %d: Out of memory!\n", data->id);
            exit(1);
        }
        data->allocated++;
        sleep(1);
        free(ptr);
        data->freed++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].allocated = 0;
        data[i].freed = 0;
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total memory allocated: %d\n", data[0].allocated * MAX_THREADS);
    printf("Total memory freed: %d\n", data[0].freed * MAX_THREADS);

    return 0;
}