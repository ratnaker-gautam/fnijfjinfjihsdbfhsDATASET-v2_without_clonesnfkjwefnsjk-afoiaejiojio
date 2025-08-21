//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Queue node
typedef struct node {
    int data;
    struct node *next;
} node_t;

// Queue
typedef struct queue {
    node_t *head;
    node_t *tail;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} queue_t;

// Create a new queue
queue_t *queue_create() {
    queue_t *queue = malloc(sizeof(queue_t));
    if (!queue) {
        return NULL;
    }

    queue->head = NULL;
    queue->tail = NULL;
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
    pthread_cond_init(&queue->not_full, NULL);

    return queue;
}

// Destroy the queue
void queue_destroy(queue_t *queue) {
    pthread_mutex_destroy(&queue->lock);
    pthread_cond_destroy(&queue->not_empty);
    pthread_cond_destroy(&queue->not_full);
    free(queue);
}

// Enqueue an item
void queue_enqueue(queue_t *queue, int data) {
    pthread_mutex_lock(&queue->lock);
    while (queue->tail && queue->tail->next) {
        pthread_cond_wait(&queue->not_full, &queue->lock);
    }

    node_t *new_node = malloc(sizeof(node_t));
    if (!new_node) {
        pthread_mutex_unlock(&queue->lock);
        return;
    }

    new_node->data = data;
    new_node->next = NULL;

    if (!queue->head) {
        queue->head = new_node;
    } else {
        queue->tail->next = new_node;
    }
    queue->tail = new_node;

    pthread_cond_signal(&queue->not_empty);
    pthread_mutex_unlock(&queue->lock);
}

// Dequeue an item
int queue_dequeue(queue_t *queue) {
    pthread_mutex_lock(&queue->lock);
    while (!queue->head) {
        pthread_cond_wait(&queue->not_empty, &queue->lock);
    }

    node_t *old_head = queue->head;
    int data = old_head->data;
    queue->head = old_head->next;
    if (!queue->head) {
        queue->tail = NULL;
    }
    free(old_head);

    pthread_cond_signal(&queue->not_full);
    pthread_mutex_unlock(&queue->lock);

    return data;
}

// Test the queue
int main() {
    queue_t *queue = queue_create();
    if (!queue) {
        return -1;
    }

    // Enqueue some items
    for (int i = 0; i < 10; i++) {
        queue_enqueue(queue, i);
    }

    // Dequeue some items
    for (int i = 0; i < 10; i++) {
        int data = queue_dequeue(queue);
        printf("%d\n", data);
    }

    // Destroy the queue
    queue_destroy(queue);

    return 0;
}