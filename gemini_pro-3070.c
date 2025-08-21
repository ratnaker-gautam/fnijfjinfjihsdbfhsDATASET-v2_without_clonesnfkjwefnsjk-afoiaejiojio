//GEMINI-pro DATASET v1.0 Category: Building a JSON Parser ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 4

typedef struct {
    char *json;
    size_t len;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} json_queue;

typedef struct {
    json_queue *queue;
    int tid;
} thread_args;

void *thread_func(void *arg) {
    thread_args *args = (thread_args *)arg;
    json_queue *queue = args->queue;
    int tid = args->tid;

    while (1) {
        pthread_mutex_lock(&queue->lock);
        while (queue->len == 0) {
            pthread_cond_wait(&queue->cond, &queue->lock);
        }
        char *json = queue->json;
        size_t len = queue->len;
        queue->json = NULL;
        queue->len = 0;
        pthread_mutex_unlock(&queue->lock);

        // Parse the JSON here
        printf("Thread %d: Parsing JSON of length %zu\n", tid, len);
        // ...

        free(json);
    }

    return NULL;
}

int main() {
    json_queue queue;
    queue.json = NULL;
    queue.len = 0;
    pthread_mutex_init(&queue.lock, NULL);
    pthread_cond_init(&queue.cond, NULL);

    pthread_t threads[MAX_THREADS];
    thread_args args[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        args[i].queue = &queue;
        args[i].tid = i;
        pthread_create(&threads[i], NULL, thread_func, &args[i]);
    }

    // Read JSON from stdin and add it to the queue
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin)) {
        size_t len = strlen(buffer);

        pthread_mutex_lock(&queue.lock);
        queue.json = realloc(queue.json, queue.len + len);
        memcpy(queue.json + queue.len, buffer, len);
        queue.len += len;
        pthread_cond_signal(&queue.cond);
        pthread_mutex_unlock(&queue.lock);
    }

    // Join the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the queue
    pthread_mutex_destroy(&queue.lock);
    pthread_cond_destroy(&queue.cond);
    free(queue.json);

    return 0;
}