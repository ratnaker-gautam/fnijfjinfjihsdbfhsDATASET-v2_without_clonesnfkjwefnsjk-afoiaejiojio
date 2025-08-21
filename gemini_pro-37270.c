//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_RECORDS 10000

typedef struct {
  int id;
  char name[256];
  int age;
} record_t;

record_t records[NUM_RECORDS];

pthread_mutex_t lock;

void* thread_func(void* arg) {
  int thread_id = (int)arg;

  for (int i = thread_id * NUM_RECORDS / NUM_THREADS; i < (thread_id + 1) * NUM_RECORDS / NUM_THREADS; i++) {
    pthread_mutex_lock(&lock);
    printf("Thread %d: %d %s %d\n", thread_id, records[i].id, records[i].name, records[i].age);
    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

int main() {
  pthread_t threads[NUM_THREADS];

  // Initialize the records
  for (int i = 0; i < NUM_RECORDS; i++) {
    records[i].id = i;
    sprintf(records[i].name, "Record %d", i);
    records[i].age = rand() % 100;
  }

  // Initialize the mutex
  pthread_mutex_init(&lock, NULL);

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void*)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&lock);

  return 0;
}