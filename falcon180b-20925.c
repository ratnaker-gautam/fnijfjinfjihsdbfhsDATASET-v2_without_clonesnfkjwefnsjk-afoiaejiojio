//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_SIZE 100000000
#define MAX_THREADS 8

typedef struct {
    char *data;
    int size;
} buffer_t;

typedef struct {
    int id;
    buffer_t *buffer;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    buffer_t *buffer = data->buffer;
    int id = data->id;

    for (int i = 0; i < buffer->size; i++) {
        char c = buffer->data[i];
        if (c == 'a') {
            buffer->data[i] = 'b';
        }
    }

    printf("Thread %d finished processing buffer of size %d\n", id, buffer->size);

    return NULL;
}

int main() {
    buffer_t buffer;
    buffer.data = (char *) malloc(MAX_SIZE);
    buffer.size = MAX_SIZE;

    for (int i = 0; i < buffer.size; i++) {
        buffer.data[i] = 'a';
    }

    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].buffer = &buffer;

        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    free(buffer.data);

    return 0;
}