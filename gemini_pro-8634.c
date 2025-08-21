//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct queue {
    node_t *head;
    node_t *tail;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
} queue_t;

void init_queue(queue_t *q) {
    q->head = NULL;
    q->tail = NULL;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->not_empty, NULL);
    pthread_cond_init(&q->not_full, NULL);
}

void enqueue(queue_t *q, int data) {
    pthread_mutex_lock(&q->lock);
    while (q->tail == NULL) {
        pthread_cond_wait(&q->not_full, &q->lock);
    }
    node_t *new_node = malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;
    if (q->tail == NULL) {
        q->head = new_node;
    } else {
        q->tail->next = new_node;
    }
    q->tail = new_node;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->lock);
}

int dequeue(queue_t *q) {
    pthread_mutex_lock(&q->lock);
    while (q->head == NULL) {
        pthread_cond_wait(&q->not_empty, &q->lock);
    }
    node_t *old_head = q->head;
    int data = old_head->data;
    q->head = old_head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(old_head);
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->lock);
    return data;
}

void destroy_queue(queue_t *q) {
    pthread_mutex_lock(&q->lock);
    while (q->head != NULL) {
        node_t *old_head = q->head;
        q->head = old_head->next;
        free(old_head);
    }
    pthread_cond_destroy(&q->not_empty);
    pthread_cond_destroy(&q->not_full);
    pthread_mutex_unlock(&q->lock);
    pthread_mutex_destroy(&q->lock);
}

int main() {
    queue_t q;
    init_queue(&q);
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    int data = dequeue(&q);
    printf("Dequeued: %d\n", data);
    data = dequeue(&q);
    printf("Dequeued: %d\n", data);
    data = dequeue(&q);
    printf("Dequeued: %d\n", data);
    destroy_queue(&q);
    return 0;
}