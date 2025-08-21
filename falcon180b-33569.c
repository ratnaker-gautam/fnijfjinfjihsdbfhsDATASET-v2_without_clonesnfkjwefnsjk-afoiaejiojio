//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 100

typedef struct {
    char data[MAX_DATA_SIZE];
    int index;
} Data;

typedef struct {
    Data *data;
    int start;
    int end;
} ThreadData;

void *thread_function(void *param) {
    ThreadData *thread_data = (ThreadData *) param;
    Data *data = thread_data->data;

    int i;
    for (i = thread_data->start; i <= thread_data->end; i++) {
        if (data[i].index == -1) {
            data[i].index = i;
        }
    }

    return NULL;
}

int main() {
    Data data[MAX_DATA_SIZE];
    int i;

    for (i = 0; i < MAX_DATA_SIZE; i++) {
        strcpy(data[i].data, "");
        data[i].index = -1;
    }

    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    int chunk_size = MAX_DATA_SIZE / num_threads;

    ThreadData thread_data[MAX_THREADS];

    for (i = 0; i < num_threads; i++) {
        thread_data[i].data = data;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == num_threads - 1)? MAX_DATA_SIZE - 1 : (i + 1) * chunk_size - 1;

        pthread_create(&threads[i], NULL, thread_function, (void *) &thread_data[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_DATA_SIZE; i++) {
        printf("Data %d: Index %d\n", i, data[i].index);
    }

    return 0;
}