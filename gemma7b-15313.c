//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_BUFFER_SIZE 1024

typedef struct file_sync_t {
    pthread_mutex_t mutex;
    pthread_cond_t cond_wait;
    char buffer[MAX_BUFFER_SIZE];
    int head, tail, free_space;
    FILE *file_ptr;
} file_sync_t;

void file_sync_init(file_sync_t *sync, FILE *file) {
    sync->file_ptr = file;
    pthread_mutex_init(&sync->mutex, NULL);
    pthread_cond_init(&sync->cond_wait, NULL);
    sync->head = sync->tail = 0;
    sync->free_space = MAX_BUFFER_SIZE;
}

void file_sync_add(file_sync_t *sync, char data) {
    pthread_mutex_lock(&sync->mutex);

    while (sync->free_space == 0) {
        pthread_cond_wait(&sync->cond_wait, &sync->mutex);
    }

    sync->buffer[sync->tail] = data;
    sync->tail++;
    sync->free_space--;

    pthread_mutex_unlock(&sync->mutex);
    pthread_cond_signal(&sync->cond_wait);
}

void file_sync_flush(file_sync_t *sync) {
    pthread_mutex_lock(&sync->mutex);

    while (sync->head != sync->tail) {
        fprintf(sync->file_ptr, "%c", sync->buffer[sync->head]);
        sync->head++;
    }

    sync->free_space = MAX_BUFFER_SIZE;
    pthread_mutex_unlock(&sync->mutex);
}

int main() {
    FILE *file = fopen("test.txt", "w");
    file_sync_t sync;
    file_sync_init(&sync, file);

    // Simulate file writes
    file_sync_add(&sync, 'a');
    file_sync_add(&sync, 'b');
    file_sync_add(&sync, 'c');

    // Flush the data to the file
    file_sync_flush(&sync);

    fclose(file);

    return 0;
}