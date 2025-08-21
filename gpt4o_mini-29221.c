//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define REQUEST_QUEUE_SIZE 10
#define NUM_WORKERS 3

typedef struct {
    char *requests[REQUEST_QUEUE_SIZE];
    int front, rear, count;
    pthread_mutex_t mutex;
    pthread_cond_t cond_var;
} RequestQueue;

RequestQueue queue;

void initialize_queue(RequestQueue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->cond_var, NULL);
}

int is_full(RequestQueue *q) {
    return q->count == REQUEST_QUEUE_SIZE;
}

int is_empty(RequestQueue *q) {
    return q->count == 0;
}

void enqueue(RequestQueue *q, char *request) {
    pthread_mutex_lock(&q->mutex);
    while (is_full(q)) {
        pthread_cond_wait(&q->cond_var, &q->mutex);
    }
    q->requests[q->rear] = request;
    q->rear = (q->rear + 1) % REQUEST_QUEUE_SIZE;
    q->count++;
    pthread_cond_signal(&q->cond_var);
    pthread_mutex_unlock(&q->mutex);
}

char *dequeue(RequestQueue *q) {
    pthread_mutex_lock(&q->mutex);
    while (is_empty(q)) {
        pthread_cond_wait(&q->cond_var, &q->mutex);
    }
    char *request = q->requests[q->front];
    q->front = (q->front + 1) % REQUEST_QUEUE_SIZE;
    q->count--;
    pthread_cond_signal(&q->cond_var);
    pthread_mutex_unlock(&q->mutex);
    return request;
}

void *worker_thread(void *arg) {
    while (1) {
        char *request = dequeue(&queue);
        printf("Processing request: %s\n", request);
        sleep(1); // Simulate processing time
        free(request);
    }
}

void simulate_browser_requests() {
    const char *test_requests[] = {
        "GET /index.html",
        "GET /styles.css",
        "GET /script.js",
        "POST /submit",
        "GET /image.png",
        "GET /data.json",
        "DELETE /remove/1",
        "PUT /update/2",
        "GET /about.html",
        "GET /contact.html"
    };

    for (int i = 0; i < 10; i++) {
        char *request = strdup(test_requests[i]);
        enqueue(&queue, request);
        printf("Enqueued: %s\n", request);
        sleep(rand() % 3); // Random sleep to simulate request timing
    }
}

int main() {
    srand(time(NULL));
    pthread_t workers[NUM_WORKERS];

    initialize_queue(&queue);

    // Create worker threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker_thread, NULL);
    }

    // Simulate browser requests
    simulate_browser_requests();

    // Join threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_cancel(workers[i]);
        pthread_join(workers[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&queue.mutex);
    pthread_cond_destroy(&queue.cond_var);

    return 0;
}