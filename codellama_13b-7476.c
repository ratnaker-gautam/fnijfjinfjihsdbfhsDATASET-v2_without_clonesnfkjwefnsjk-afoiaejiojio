//Code Llama-13B DATASET v1.0 Category: Threading Library Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10

// Thread structure
typedef struct {
    void* (*func)(void*);
    void* arg;
} Thread;

// Thread pool structure
typedef struct {
    Thread threads[MAX_THREADS];
    int num_threads;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} ThreadPool;

// Initialize the thread pool
void init_thread_pool(ThreadPool* pool) {
    pool->num_threads = 0;
    pthread_mutex_init(&pool->lock, NULL);
    pthread_cond_init(&pool->cond, NULL);
}

// Add a new thread to the pool
void add_thread(ThreadPool* pool, void* (*func)(void*), void* arg) {
    pthread_mutex_lock(&pool->lock);
    pool->threads[pool->num_threads].func = func;
    pool->threads[pool->num_threads].arg = arg;
    pool->num_threads++;
    pthread_mutex_unlock(&pool->lock);
    pthread_cond_signal(&pool->cond);
}

// Wait for all threads to complete
void wait_for_threads(ThreadPool* pool) {
    pthread_mutex_lock(&pool->lock);
    while (pool->num_threads > 0) {
        pthread_cond_wait(&pool->cond, &pool->lock);
    }
    pthread_mutex_unlock(&pool->lock);
}

// Destroy the thread pool
void destroy_thread_pool(ThreadPool* pool) {
    pthread_mutex_destroy(&pool->lock);
    pthread_cond_destroy(&pool->cond);
}

// Example usage
void* worker_func(void* arg) {
    // Do some work
    printf("Worker function called with argument: %s\n", (char*)arg);
    return NULL;
}

int main() {
    ThreadPool pool;
    init_thread_pool(&pool);
    add_thread(&pool, worker_func, "hello");
    add_thread(&pool, worker_func, "world");
    wait_for_threads(&pool);
    destroy_thread_pool(&pool);
    return 0;
}