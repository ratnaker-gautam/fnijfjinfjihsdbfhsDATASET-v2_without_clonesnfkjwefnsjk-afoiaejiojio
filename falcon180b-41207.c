//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 256

typedef struct {
    char input_buffer[BUFFER_SIZE];
    char output_buffer[BUFFER_SIZE];
    int buffer_index;
} thread_data_t;

void *encrypt_thread(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    while(data->buffer_index < BUFFER_SIZE) {
        data->input_buffer[data->buffer_index] = data->output_buffer[data->buffer_index] ^ 0xAA;
        data->buffer_index++;
    }

    return NULL;
}

void *decrypt_thread(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    while(data->buffer_index < BUFFER_SIZE) {
        data->output_buffer[data->buffer_index] = data->input_buffer[data->buffer_index] ^ 0xAA;
        data->buffer_index++;
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    for(int i=0; i<MAX_THREADS; i++) {
        data[i].buffer_index = 0;
        strcpy(data[i].input_buffer, "Hello, world!");
        strcpy(data[i].output_buffer, "");

        if(i % 2 == 0) {
            pthread_create(&threads[i], NULL, encrypt_thread, &data[i]);
        } else {
            pthread_create(&threads[i], NULL, decrypt_thread, &data[i]);
        }
    }

    for(int i=0; i<MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for(int i=0; i<MAX_THREADS; i++) {
        printf("Thread %d output: %s\n", i, data[i].output_buffer);
    }

    return 0;
}