//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_BUFFER_SIZE 1024

struct file_synchronizer {
  pthread_mutex_t mutex;
  pthread_cond_t cond_wait;
  char buffer[MAX_BUFFER_SIZE];
  int head;
  int tail;
  int size;
  FILE *file_ptr;
};

void file_synchronizer_init(struct file_synchronizer *sync, FILE *file) {
  pthread_mutex_init(&sync->mutex, NULL);
  pthread_cond_init(&sync->cond_wait, NULL);
  sync->file_ptr = file;
  sync->head = 0;
  sync->tail = 0;
  sync->size = 0;
}

void file_synchronizer_add(struct file_synchronizer *sync, char data) {
  pthread_mutex_lock(&sync->mutex);
  if (sync->size == MAX_BUFFER_SIZE) {
    pthread_cond_wait(&sync->cond_wait, &sync->mutex);
  }
  sync->buffer[sync->tail] = data;
  sync->tail = (sync->tail + 1) % MAX_BUFFER_SIZE;
  sync->size++;
  pthread_mutex_unlock(&sync->mutex);
}

void file_synchronizer_flush(struct file_synchronizer *sync) {
  pthread_mutex_lock(&sync->mutex);
  if (sync->size) {
    fprintf(sync->file_ptr, "%c", sync->buffer[sync->head]);
    sync->head = (sync->head + 1) % MAX_BUFFER_SIZE;
    sync->size--;
  }
  pthread_mutex_unlock(&sync->mutex);
}

int main() {
  FILE *file = fopen("test.txt", "w");
  struct file_synchronizer sync;
  file_synchronizer_init(&sync, file);

  // Simulate some file writing
  for (int i = 0; i < 100; i++) {
    file_synchronizer_add(&sync, 'a' + i);
  }

  // Flush the data to the file
  file_synchronizer_flush(&sync);

  fclose(file);
  return 0;
}