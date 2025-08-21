//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX_FILE_SIZE 1000000

typedef struct thread_data {
    char *filename;
    FILE *file;
    int thread_id;
} thread_data_t;

void *scan_file(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    char buffer[1024];
    int bytes_read;
    int i;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), data->file)) > 0) {
        for (i = 0; i < bytes_read; i++) {
            if (isprint(buffer[i]) == 0) {
                printf("Thread %d: Suspicious character found at offset %d in file %s\n",
                       data->thread_id, i, data->filename);
            }
        }
    }

    fclose(data->file);
    free(data);
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[10];
    thread_data_t data[10];
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    for (i = 0; i < 10; i++) {
        data[i].filename = NULL;
        data[i].file = NULL;
        data[i].thread_id = i + 1;
    }

    for (i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, scan_file, &data[i]);
    }

    for (i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}