//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

// Struct for passing data between threads
typedef struct {
    char *filename;
    int thread_id;
} thread_data_t;

void *recover_data(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    FILE *file;
    char line[1024];

    // Open the file for reading
    file = fopen(data->filename, "r");
    if (file == NULL) {
        printf("Thread %d: Error opening file %s\n", data->thread_id, data->filename);
        return NULL;
    }

    // Read the file line by line and print to console
    while (fgets(line, sizeof(line), file)!= NULL) {
        printf("Thread %d: %s", data->thread_id, line);
    }

    // Close the file
    fclose(file);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;

    // Initialize thread data
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].filename = "file.txt";
        data[i].thread_id = i + 1;
    }

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, recover_data, &data[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}