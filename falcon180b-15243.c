//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUF_SIZE 1024

typedef struct {
    char *filename;
    int thread_id;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *td = (thread_data_t *) arg;
    FILE *fp = fopen(td->filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", td->filename);
        exit(1);
    }

    char buf[BUF_SIZE];
    int bytes_read = 0;
    while ((bytes_read = fread(buf, 1, BUF_SIZE, fp)) > 0) {
        printf("Thread %d read %d bytes from file %s\n", td->thread_id, bytes_read, td->filename);
        fwrite(buf, 1, bytes_read, stdout);
    }

    fclose(fp);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        char filename[20];
        sprintf(filename, "thread%d.txt", i);
        data[i].filename = filename;
        data[i].thread_id = i;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}