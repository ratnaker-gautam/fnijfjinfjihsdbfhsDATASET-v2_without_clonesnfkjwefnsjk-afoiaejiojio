//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    FILE *file;
    char *buffer;
    size_t buffer_size;
    size_t buffer_used;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} csv_reader_t;

csv_reader_t *csv_reader_create(const char *filename) {
    csv_reader_t *reader = malloc(sizeof(csv_reader_t));
    if (reader == NULL) {
        return NULL;
    }

    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        free(reader);
        return NULL;
    }

    reader->buffer = malloc(1024);
    if (reader->buffer == NULL) {
        fclose(reader->file);
        free(reader);
        return NULL;
    }

    reader->buffer_size = 1024;
    reader->buffer_used = 0;
    pthread_mutex_init(&reader->mutex, NULL);
    pthread_cond_init(&reader->cond, NULL);

    return reader;
}

void csv_reader_destroy(csv_reader_t *reader) {
    pthread_mutex_destroy(&reader->mutex);
    pthread_cond_destroy(&reader->cond);
    free(reader->buffer);
    fclose(reader->file);
    free(reader);
}

int csv_reader_read_line(csv_reader_t *reader, char **line, size_t *line_size) {
    pthread_mutex_lock(&reader->mutex);

    while (reader->buffer_used == 0) {
        pthread_cond_wait(&reader->cond, &reader->mutex);
    }

    char *newline = strchr(reader->buffer, '\n');
    if (newline == NULL) {
        // No newline found, so the buffer is full.
        *line = reader->buffer;
        *line_size = reader->buffer_used;
        reader->buffer_used = 0;
        pthread_mutex_unlock(&reader->mutex);
        return 1;
    }

    *line = reader->buffer;
    *line_size = newline - reader->buffer;
    reader->buffer_used -= *line_size + 1;
    memmove(reader->buffer, newline + 1, reader->buffer_used);
    pthread_mutex_unlock(&reader->mutex);
    return 1;
}

void *csv_reader_thread(void *arg) {
    csv_reader_t *reader = (csv_reader_t *)arg;

    while (1) {
        pthread_mutex_lock(&reader->mutex);

        if (feof(reader->file)) {
            pthread_cond_broadcast(&reader->cond);
            pthread_mutex_unlock(&reader->mutex);
            break;
        }

        char *line = NULL;
        size_t line_size = 0;
        if (csv_reader_read_line(reader, &line, &line_size)) {
            // Process the line here.
            printf("%s", line);
        }

        pthread_mutex_unlock(&reader->mutex);
    }

    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    csv_reader_t *reader = csv_reader_create(argv[1]);
    if (reader == NULL) {
        fprintf(stderr, "Error creating CSV reader.\n");
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, csv_reader_thread, reader)) {
            fprintf(stderr, "Error creating thread.\n");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL)) {
            fprintf(stderr, "Error joining thread.\n");
            return EXIT_FAILURE;
        }
    }

    csv_reader_destroy(reader);

    return EXIT_SUCCESS;
}