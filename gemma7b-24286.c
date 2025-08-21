//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_BUFFER_SIZE 1024

typedef struct file_sync_t {
  pthread_mutex_t mutex;
  pthread_cond_t cond_wait;
  char buffer[MAX_BUFFER_SIZE];
  int head, tail, size, free_space;
} file_sync_t;

void file_sync_init(file_sync_t *sync) {
  pthread_mutex_init(&sync->mutex, NULL);
  pthread_cond_init(&sync->cond_wait, NULL);
  sync->head = sync->tail = 0;
  sync->size = sync->free_space = MAX_BUFFER_SIZE;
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

char file_sync_read(file_sync_t *sync) {
  pthread_mutex_lock(&sync->mutex);

  while (sync->head == sync->tail) {
    pthread_cond_wait(&sync->cond_wait, &sync->mutex);
  }

  char data = sync->buffer[sync->head];
  sync->head++;

  sync->free_space++;

  pthread_mutex_unlock(&sync->mutex);
  pthread_cond_signal(&sync->cond_wait);

  return data;
}

int main() {
  file_sync_t sync;
  file_sync_init(&sync);

  // Simulate post-apocalyptic file sharing
  file_sync_add(&sync, 'a');
  file_sync_add(&sync, 'b');
  file_sync_add(&sync, 'c');

  char data = file_sync_read(&sync);
  printf("%c\n", data);

  return 0;
}