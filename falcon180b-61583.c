//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define BUFFER_SIZE 8192
#define NUM_THREADS 4

typedef struct {
    char *input_file;
    char *output_file;
    int thread_id;
} thread_data_t;

void *encrypt_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    FILE *input_file = fopen(data->input_file, "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return NULL;
    }

    FILE *output_file = fopen(data->output_file, "wb");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return NULL;
    }

    unsigned char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input_file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= data->thread_id;
        }
        bytes_written = fwrite(buffer, 1, bytes_read, output_file);
        if (bytes_written!= bytes_read) {
            printf("Error: Could not write to output file.\n");
            fclose(input_file);
            fclose(output_file);
            return NULL;
        }
    }

    fclose(input_file);
    fclose(output_file);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];

    char input_file[100] = "input.txt";
    char output_file[100] = "output.txt";

    for (int i = 0; i < NUM_THREADS; i++) {
        sprintf(thread_data[i].input_file, "input_%d.txt", i);
        sprintf(thread_data[i].output_file, "output_%d.txt", i);
        thread_data[i].thread_id = i;

        pthread_create(&threads[i], NULL, encrypt_thread, (void *) &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}