//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

#define QUEUE_SIZE 10

typedef struct Queue {
    uint8_t data[QUEUE_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t size;
} Queue;

void queue_init(Queue *queue) {
    queue->head = 0;
    queue->tail = 0;
    queue->size = 0;
}

bool queue_is_full(const Queue *queue) {
    return queue->size == QUEUE_SIZE;
}

bool queue_is_empty(const Queue *queue) {
    return queue->size == 0;
}

void queue_push(Queue *queue, const uint8_t data) {
    if (queue_is_full(queue)) {
        fprintf(stderr, "Queue is full.\n");
        return;
    }

    queue->data[queue->tail] = data;
    queue->tail = (queue->tail + 1) % QUEUE_SIZE;
    queue->size++;
}

uint8_t queue_pop(Queue *queue) {
    if (queue_is_empty(queue)) {
        fprintf(stderr, "Queue is empty.\n");
        return 0;
    }

    uint8_t data = queue->data[queue->head];
    queue->head = (queue->head + 1) % QUEUE_SIZE;
    queue->size--;

    return data;
}

void queue_print(const Queue *queue) {
    if (queue_is_empty(queue)) {
        printf("Queue is empty.\n");
        return;
    }

    printf("Queue: [");
    for (uint8_t i = queue->head; i != queue->tail; i = (i + 1) % QUEUE_SIZE) {
        printf("%u, ", queue->data[i]);
    }
    printf("%u]\n", queue->data[queue->tail]);
}

int main() {
    Queue queue;
    queue_init(&queue);

    queue_push(&queue, 5);
    queue_push(&queue, 10);
    queue_push(&queue, 15);

    queue_print(&queue);

    uint8_t data = queue_pop(&queue);
    printf("Popped: %u\n", data);

    queue_print(&queue);

    return 0;
}