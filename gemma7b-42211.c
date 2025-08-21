//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define BUFFER_SIZE 10

typedef struct file_sync_t {
    pthread_mutex_t mutex;
    pthread_cond_t cond_wait;
    char buffer[BUFFER_SIZE];
    int head;
    int tail;
    int data_size;
} file_sync_t;

file_sync_t file_sync;

void file_sync_init() {
    pthread_mutex_init(&file_sync.mutex, NULL);
    pthread_cond_init(&file_sync.cond_wait, NULL);
    file_sync.head = 0;
    file_sync.tail = 0;
    file_sync.data_size = 0;
}

void file_sync_add(char data) {
    pthread_mutex_lock(&file_sync.mutex);

    if (file_sync.data_size == BUFFER_SIZE) {
        pthread_cond_wait(&file_sync.cond_wait, &file_sync.mutex);
    }

    file_sync.buffer[file_sync.tail] = data;
    file_sync.tail = (file_sync.tail + 1) % BUFFER_SIZE;
    file_sync.data_size++;

    pthread_mutex_unlock(&file_sync.mutex);
}

int main() {
    file_sync_init();

    // Simulate data addition
    file_sync_add('a');
    file_sync_add('b');
    file_sync_add('c');
    file_sync_add('d');

    // Print data from the buffer
    for (int i = 0; i < file_sync.data_size; i++) {
        printf("%c ", file_sync.buffer[i]);
    }

    return 0;
}