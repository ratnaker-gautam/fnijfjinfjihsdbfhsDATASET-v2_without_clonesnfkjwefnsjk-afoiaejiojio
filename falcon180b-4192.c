//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024

typedef struct {
    char input_file[100];
    char output_file[100];
    int thread_id;
} thread_data_t;

void *encrypt_file(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    FILE *input_file, *output_file;
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    input_file = fopen(data->input_file, "rb");
    if (input_file == NULL) {
        printf("Thread %d: Error opening input file.\n", data->thread_id);
        exit(1);
    }

    output_file = fopen(data->output_file, "wb");
    if (output_file == NULL) {
        printf("Thread %d: Error opening output file.\n", data->thread_id);
        exit(1);
    }

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input_file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= 0xAA;
        }
        bytes_written = fwrite(buffer, 1, bytes_read, output_file);
        if (bytes_written!= bytes_read) {
            printf("Thread %d: Error writing to output file.\n", data->thread_id);
            exit(1);
        }
    }

    fclose(input_file);
    fclose(output_file);

    printf("Thread %d: File encryption completed successfully.\n", data->thread_id);
    exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        sprintf(data[i].input_file, "input_%d.txt", i);
        sprintf(data[i].output_file, "output_%d.txt", i);
        data[i].thread_id = i;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_file, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}