//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4
#define MAX_DATA_SIZE 1024

typedef struct {
    int id;
    char *data;
    int size;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < data->size; i++) {
        if (data->data[i] == 'a') {
            data->data[i] = 'b';
        }
    }

    printf("Thread %d finished watermarking\n", data->id);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];
    int i, j;

    char input_data[MAX_DATA_SIZE] = "This is a test string for watermarking.";

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].data = (char *) malloc(MAX_DATA_SIZE);
        data[i].size = strlen(input_data);

        strcpy(data[i].data, input_data);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Watermarking completed\n");

    return 0;
}