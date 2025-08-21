//GEMINI-pro DATASET v1.0 Category: File handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct {
    FILE *file;
    char *buffer;
    size_t buffer_size;
    size_t buffer_used;
} file_buffer;

pthread_mutex_t buffer_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t buffer_cond = PTHREAD_COND_INITIALIZER;

void *file_reader(void *arg) {
    file_buffer *fb = (file_buffer *)arg;

    while (1) {
        pthread_mutex_lock(&buffer_mutex);
        while (fb->buffer_used == 0) {
            pthread_cond_wait(&buffer_cond, &buffer_mutex);
        }

        size_t bytes_read = fread(fb->buffer + fb->buffer_used, 1, fb->buffer_size - fb->buffer_used, fb->file);
        if (bytes_read == 0) {
            pthread_cond_signal(&buffer_cond);
            pthread_mutex_unlock(&buffer_mutex);
            break;
        }

        fb->buffer_used += bytes_read;
        pthread_cond_signal(&buffer_cond);
        pthread_mutex_unlock(&buffer_mutex);
    }

    return NULL;
}

void *file_writer(void *arg) {
    file_buffer *fb = (file_buffer *)arg;

    while (1) {
        pthread_mutex_lock(&buffer_mutex);
        while (fb->buffer_used == 0) {
            pthread_cond_wait(&buffer_cond, &buffer_mutex);
        }

        size_t bytes_written = fwrite(fb->buffer, 1, fb->buffer_used, stdout);
        if (bytes_written == 0) {
            pthread_cond_signal(&buffer_cond);
            pthread_mutex_unlock(&buffer_mutex);
            break;
        }

        fb->buffer_used -= bytes_written;

        if (fb->buffer_used == 0) {
            pthread_cond_signal(&buffer_cond);
            pthread_mutex_unlock(&buffer_mutex);
            break;
        }

        memmove(fb->buffer, fb->buffer + bytes_written, fb->buffer_used);
    }

    return NULL;
}

int main() {
    file_buffer fb;
    fb.file = fopen("input.txt", "r");
    if (fb.file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fb.buffer_size = 1024;
    fb.buffer = malloc(fb.buffer_size);
    if (fb.buffer == NULL) {
        perror("malloc");
        fclose(fb.file);
        return EXIT_FAILURE;
    }

    fb.buffer_used = 0;

    pthread_t reader_thread;
    if (pthread_create(&reader_thread, NULL, file_reader, &fb) != 0) {
        perror("pthread_create");
        fclose(fb.file);
        free(fb.buffer);
        return EXIT_FAILURE;
    }

    pthread_t writer_thread;
    if (pthread_create(&writer_thread, NULL, file_writer, &fb) != 0) {
        perror("pthread_create");
        fclose(fb.file);
        free(fb.buffer);
        pthread_join(reader_thread, NULL);
        return EXIT_FAILURE;
    }

    pthread_join(reader_thread, NULL);
    pthread_join(writer_thread, NULL);

    fclose(fb.file);
    free(fb.buffer);

    return EXIT_SUCCESS;
}