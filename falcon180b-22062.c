//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    char *filename;
};

void *extract_metadata(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    FILE *file;
    char line[1024];
    char *token;

    file = fopen(data->filename, "r");
    if (file == NULL) {
        printf("Thread %d: Unable to open file %s\n", data->thread_id, data->filename);
        return NULL;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            printf("Thread %d: Token - %s\n", data->thread_id, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].filename = "metadata.txt";
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, extract_metadata, &data[i]);
        if (rc) {
            printf("Error: Unable to create thread %d, %s\n", i + 1, strerror(rc));
            exit(1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}