//Falcon2-11B DATASET v1.0 Category: Data recovery tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define NUM_THREADS 4

typedef struct {
    char data[BUFFER_SIZE];
    int index;
    int thread_id;
} thread_data_t;

void* read_file_thread(void* thread_data) {
    thread_data_t* td = (thread_data_t*)thread_data;
    FILE* file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return NULL;
    }
    int bytes_read = fread(td->data, sizeof(char), BUFFER_SIZE, file);
    fclose(file);
    td->index = bytes_read;
    pthread_exit(NULL);
}

void* write_file_thread(void* thread_data) {
    thread_data_t* td = (thread_data_t*)thread_data;
    FILE* file = fopen("recovered.txt", "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return NULL;
    }
    int bytes_written = fwrite(td->data, sizeof(char), td->index, file);
    fclose(file);
    td->index = 0;
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].data[0] = '\0';
        data[i].index = 0;
        data[i].thread_id = i;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, read_file_thread, (void*)&data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        FILE* file = fopen("recovered.txt", "a");
        if (file == NULL) {
            printf("Error opening file!\n");
            return 1;
        }
        int bytes_written = fwrite(data[i].data, sizeof(char), data[i].index, file);
        fclose(file);
        printf("Recovered %d bytes from thread %d\n", bytes_written, i);
    }

    return 0;
}