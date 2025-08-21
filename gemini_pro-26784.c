//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 10

typedef struct {
  int buf[BUFFER_SIZE];
  int head;
  int tail;
  sem_t full;
  sem_t empty;
} buf_t;

void *producer(void *arg) {
  buf_t *buf = (buf_t *)arg;

  for (int i = 0; i < 100; i++) {
    sem_wait(&buf->empty);
    buf->buf[buf->head++] = i;
    buf->head = buf->head % BUFFER_SIZE;
    sem_post(&buf->full);
  }

  pthread_exit(NULL);
}

void *consumer(void *arg) {
  buf_t *buf = (buf_t *)arg;

  for (int i = 0; i < 100; i++) {
    sem_wait(&buf->full);
    printf("%d\n", buf->buf[buf->tail++]);
    buf->tail = buf->tail % BUFFER_SIZE;
    sem_post(&buf->empty);
  }

  pthread_exit(NULL);
}

int main() {
  buf_t buf;
  pthread_t producer_tid;
  pthread_t consumer_tid;

  buf.head = 0;
  buf.tail = 0;
  sem_init(&buf.full, 0, 0);
  sem_init(&buf.empty, 0, BUFFER_SIZE);

  pthread_create(&producer_tid, NULL, producer, &buf);
  pthread_create(&consumer_tid, NULL, consumer, &buf);

  pthread_join(producer_tid, NULL);
  pthread_join(consumer_tid, NULL);

  sem_destroy(&buf.full);
  sem_destroy(&buf.empty);

  return 0;
}