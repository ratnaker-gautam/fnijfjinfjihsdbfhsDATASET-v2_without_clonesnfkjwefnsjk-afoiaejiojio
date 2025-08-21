//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 5

struct FileSynchronizer {
  char buffer[BUFFER_SIZE];
  int head, tail, size;
  FILE *file_ptr;
  pthread_mutex_t mutex;
  pthread_cond_t cond_wait;
};

void file_synchronizer_init(struct FileSynchronizer *sync) {
  sync->head = 0;
  sync->tail = 0;
  sync->size = 0;
  sync->file_ptr = NULL;
  pthread_mutex_init(&sync->mutex, NULL);
  pthread_cond_init(&sync->cond_wait, NULL);
}

void file_synchronizer_add(struct FileSynchronizer *sync, char data) {
  pthread_mutex_lock(&sync->mutex);

  if (sync->size == BUFFER_SIZE) {
    pthread_cond_wait(&sync->cond_wait, &sync->mutex);
  }

  sync->buffer[sync->tail] = data;
  sync->tail = (sync->tail + 1) % BUFFER_SIZE;
  sync->size++;

  pthread_mutex_unlock(&sync->mutex);
  pthread_cond_signal(&sync->cond_wait);
}

int main() {
  struct FileSynchronizer sync;
  file_synchronizer_init(&sync);

  // Simulate file writes
  file_synchronizer_add(&sync, 'a');
  file_synchronizer_add(&sync, 'b');
  file_synchronizer_add(&sync, 'c');
  file_synchronizer_add(&sync, 'd');
  file_synchronizer_add(&sync, 'e');

  return 0;
}