//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    FILE *fp;
    char *line;
    size_t len;
    pthread_mutex_t lock;
} csv_reader_t;

void *csv_reader_thread(void *arg) {
    csv_reader_t *reader = (csv_reader_t *)arg;

    while (1) {
        pthread_mutex_lock(&reader->lock);
        if (getline(&reader->line, &reader->len, reader->fp) == -1) {
            pthread_mutex_unlock(&reader->lock);
            break;
        }
        pthread_mutex_unlock(&reader->lock);

        // Process the line here
        printf("%s", reader->line);
    }

    return NULL;
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    csv_reader_t reader;
    reader.fp = fp;
    reader.line = NULL;
    reader.len = 0;
    pthread_mutex_init(&reader.lock, NULL);

    pthread_t thread;
    pthread_create(&thread, NULL, csv_reader_thread, &reader);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    // Cleanup
    fclose(fp);
    free(reader.line);
    pthread_mutex_destroy(&reader.lock);

    return EXIT_SUCCESS;
}