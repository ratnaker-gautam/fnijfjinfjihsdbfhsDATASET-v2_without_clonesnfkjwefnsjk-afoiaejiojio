//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: single-threaded
#

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUEUE_SIZE 10

typedef struct queue_tag
{
    int items[MAX_QUEUE_SIZE];
    int head;
    int tail;
} queue_t;

void init_queue(queue_t *queue)
{
    queue->head = 0;
    queue->tail = 0;
}

int is_queue_full(queue_t *queue)
{
    return (queue->tail + 1) % MAX_QUEUE_SIZE == queue->head;
}

int is_queue_empty(queue_t *queue)
{
    return queue->head == queue->tail;
}

int enqueue(queue_t *queue, int data)
{
    if (is_queue_full(queue)) {
        return 0;
    }

    queue->items[queue->tail] = data;
    queue->tail = (queue->tail + 1) % MAX_QUEUE_SIZE;

    return 1;
}

int dequeue(queue_t *queue, int *data)
{
    if (is_queue_empty(queue)) {
        return 0;
    }

    *data = queue->items[queue->head];
    queue->head = (queue->head + 1) % MAX_QUEUE_SIZE;

    return 1;
}

void print_queue(const queue_t *queue)
{
    int i;
    for (i = queue->head; i != queue->tail; i = (i + 1) % MAX_QUEUE_SIZE) {
        printf("%d ", queue->items[i]);
    }
    printf("\n");
}

int main(void)
{
    queue_t queue;
    int data;
    int i;

    init_queue(&queue);

    for (i = 0; i < MAX_QUEUE_SIZE; i++) {
        if (enqueue(&queue, i)) {
            printf("Enqueue: %d\n", i);
        } else {
            printf("Error: Queue is full\n");
            break;
        }
    }

    print_queue(&queue);

    for (i = 0; i < MAX_QUEUE_SIZE / 2; i++) {
        if (dequeue(&queue, &data)) {
            printf("Dequeue: %d\n", data);
        } else {
            printf("Error: Queue is empty\n");
            break;
        }
    }

    print_queue(&queue);

    return 0;
}