//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_FILE_SIZE 1000000

typedef struct {
    char *filename;
    int thread_id;
} thread_data;

void *recover_data(void *arg) {
    thread_data *data = (thread_data *) arg;
    FILE *file = fopen(data->filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", data->filename);
        return NULL;
    }

    char buffer[MAX_FILE_SIZE];
    int bytes_read = 0;
    while ((bytes_read = fread(buffer, sizeof(char), MAX_FILE_SIZE, file)) > 0) {
        printf("Thread %d recovered %d bytes of data from file %s\n", data->thread_id, bytes_read, data->filename);
    }

    fclose(file);
    return NULL;
}

int main() {
    char *filenames[] = {"file1.txt", "file2.txt", "file3.txt", "file4.txt", "file5.txt"};
    int num_files = sizeof(filenames) / sizeof(filenames[0]);

    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    for (int i = 0; i < num_files; i++) {
        data[i].filename = filenames[i];
        data[i].thread_id = i + 1;

        int rc = pthread_create(&threads[i], NULL, recover_data, &data[i]);
        if (rc) {
            printf("Error: Could not create thread %d\n", i + 1);
            return 1;
        }
    }

    for (int i = 0; i < num_files; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}