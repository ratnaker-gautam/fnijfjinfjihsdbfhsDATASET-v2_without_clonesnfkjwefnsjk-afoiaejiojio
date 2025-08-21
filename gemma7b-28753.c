//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_BUFFER_SIZE 1024

typedef struct FileSynchronizer {
  pthread_mutex_t mutex;
  pthread_cond_t cond_wait;
  char buffer[MAX_BUFFER_SIZE];
  int head, tail, size, is_empty, is_full;
} FileSynchronizer;

void file_synchronizer_init(FileSynchronizer *sync) {
  pthread_mutex_init(&sync->mutex, NULL);
  pthread_cond_init(&sync->cond_wait, NULL);
  sync->head = 0;
  sync->tail = 0;
  sync->size = 0;
  sync->is_empty = 1;
  sync->is_full = 0;
}

int file_synchronizer_add(FileSynchronizer *sync, char data) {
  pthread_mutex_lock(&sync->mutex);

  while (sync->is_full) {
    pthread_cond_wait(&sync->cond_wait, &sync->mutex);
  }

  sync->buffer[sync->tail] = data;
  sync->tail = (sync->tail + 1) % MAX_BUFFER_SIZE;
  sync->size++;
  sync->is_empty = 0;

  pthread_mutex_unlock(&sync->mutex);

  pthread_cond_signal(&sync->cond_wait);

  return 0;
}

int file_synchronizer_read(FileSynchronizer *sync, char *data) {
  pthread_mutex_lock(&sync->mutex);

  while (sync->is_empty) {
    pthread_cond_wait(&sync->cond_wait, &sync->mutex);
  }

  *data = sync->buffer[sync->head];
  sync->head = (sync->head + 1) % MAX_BUFFER_SIZE;
  sync->size--;
  sync->is_full = 0;

  pthread_mutex_unlock(&sync->mutex);

  pthread_cond_signal(&sync->cond_wait);

  return 0;
}

int main() {
  FileSynchronizer sync;
  file_synchronizer_init(&sync);

  // Add data to the synchronizer
  file_synchronizer_add(&sync, 'a');
  file_synchronizer_add(&sync, 'b');
  file_synchronizer_add(&sync, 'c');

  // Read data from the synchronizer
  char data;
  file_synchronizer_read(&sync, &data);
  printf("%c\n", data);

  return 0;
}