//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#define MAX_QUEUED_CALLS 100

typedef struct {
  void *(*func)(void *arg);
  void *arg;
} thread_call_t;

typedef struct {
  pthread_t *threads;
  size_t num_threads;
  thread_call_t *queue;
  size_t queue_front;
  size_t queue_rear;
  pthread_mutex_t queue_lock;
  pthread_cond_t queue_cond;
} thread_pool_t;

thread_pool_t *thread_pool_create(size_t num_threads);
void thread_pool_destroy(thread_pool_t *pool);
int thread_pool_add_call(thread_pool_t *pool, void *(*func)(void *arg), void *arg);

void *thread_function(void *arg);

int main() {
  thread_pool_t *pool = thread_pool_create(4);

  // Add some calls to the thread pool
  for (int i = 0; i < 100; i++) {
    char *str = malloc(100);
    sprintf(str, "Hello from thread %d!", i);
    thread_pool_add_call(pool, (void *(*)(void *))printf, str);
  }

  // Wait for all the calls to complete
  thread_pool_destroy(pool);

  return 0;
}

thread_pool_t *thread_pool_create(size_t num_threads) {
  thread_pool_t *pool = malloc(sizeof(thread_pool_t));
  if (pool == NULL) {
    return NULL;
  }

  pool->threads = malloc(sizeof(pthread_t) * num_threads);
  if (pool->threads == NULL) {
    free(pool);
    return NULL;
  }

  pool->num_threads = num_threads;
  pool->queue = malloc(sizeof(thread_call_t) * MAX_QUEUED_CALLS);
  if (pool->queue == NULL) {
    free(pool->threads);
    free(pool);
    return NULL;
  }

  pool->queue_front = 0;
  pool->queue_rear = 0;
  pthread_mutex_init(&pool->queue_lock, NULL);
  pthread_cond_init(&pool->queue_cond, NULL);

  // Create the threads
  for (size_t i = 0; i < num_threads; i++) {
    if (pthread_create(&pool->threads[i], NULL, thread_function, pool) != 0) {
      // Error creating thread
      for (size_t j = 0; j < i; j++) {
        pthread_cancel(pool->threads[j]);
      }
      free(pool->threads);
      free(pool->queue);
      free(pool);
      return NULL;
    }
  }

  return pool;
}

void thread_pool_destroy(thread_pool_t *pool) {
  // Cancel all the threads
  for (size_t i = 0; i < pool->num_threads; i++) {
    pthread_cancel(pool->threads[i]);
  }

  // Wait for all the threads to exit
  for (size_t i = 0; i < pool->num_threads; i++) {
    pthread_join(pool->threads[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&pool->queue_lock);
  pthread_cond_destroy(&pool->queue_cond);

  // Free the memory
  free(pool->threads);
  free(pool->queue);
  free(pool);
}

int thread_pool_add_call(thread_pool_t *pool, void *(*func)(void *arg), void *arg) {
  // Lock the queue
  pthread_mutex_lock(&pool->queue_lock);

  // Wait for the queue to have space
  while ((pool->queue_rear + 1) % MAX_QUEUED_CALLS == pool->queue_front) {
    pthread_cond_wait(&pool->queue_cond, &pool->queue_lock);
  }

  // Add the call to the queue
  pool->queue[pool->queue_rear].func = func;
  pool->queue[pool->queue_rear].arg = arg;
  pool->queue_rear = (pool->queue_rear + 1) % MAX_QUEUED_CALLS;

  // Unlock the queue
  pthread_mutex_unlock(&pool->queue_lock);

  // Signal that the queue is no longer empty
  pthread_cond_signal(&pool->queue_cond);

  return 0;
}

void *thread_function(void *arg) {
  thread_pool_t *pool = (thread_pool_t *)arg;

  while (1) {
    // Lock the queue
    pthread_mutex_lock(&pool->queue_lock);

    // Wait for the queue to have something to do
    while (pool->queue_front == pool->queue_rear) {
      pthread_cond_wait(&pool->queue_cond, &pool->queue_lock);
    }

    // Get the next call from the queue
    thread_call_t call = pool->queue[pool->queue_front];
    pool->queue_front = (pool->queue_front + 1) % MAX_QUEUED_CALLS;

    // Unlock the queue
    pthread_mutex_unlock(&pool->queue_lock);

    // Call the function
    call.func(call.arg);

    // Signal that the queue has space again
    pthread_cond_signal(&pool->queue_cond);
  }

  return NULL;
}