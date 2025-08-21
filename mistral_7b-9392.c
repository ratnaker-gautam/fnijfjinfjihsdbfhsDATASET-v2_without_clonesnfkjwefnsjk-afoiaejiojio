//MISTRAL-7B DATASET v1.0 Category: Queue Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WISPY_QUEUE_SIZE 10

typedef struct wiz_queue {
    int front, rear;
    char data[WISPY_QUEUE_SIZE][20];
} wiz_queue;

void wiz_queue_init(wiz_queue *q) {
    q->front = 0;
    q->rear = 0;
}

int wiz_queue_is_full(wiz_queue *q) {
    return ((q->rear + 1) % WISPY_QUEUE_SIZE == q->front);
}

int wiz_queue_is_empty(wiz_queue *q) {
    return (q->front == q->rear);
}

void wiz_queue_enqueue(wiz_queue *q, const char *str) {
    if (wiz_queue_is_full(q)) {
        printf("Error: Ringbuffer is full.\n");
        return;
    }

    strcpy(q->data[q->rear], str);
    q->rear = (q->rear + 1) % WISPY_QUEUE_SIZE;
}

const char *wiz_queue_dequeue(wiz_queue *q) {
    if (wiz_queue_is_empty(q)) {
        printf("Error: Ringbuffer is empty.\n");
        return NULL;
    }

    const char *str = q->data[q->front];
    q->front = (q->front + 1) % WISPY_QUEUE_SIZE;
    return str;
}

int main() {
    wiz_queue whimsy;
    wiz_queue_init(&whimsy);

    printf("Welcome to Whimsywood's Enchanted Ringbuffer!\n");

    // Enqueue some magical items
    wiz_queue_enqueue(&whimsy, "A golden apple");
    wiz_queue_enqueue(&whimsy, "A unicorn horn");
    wiz_queue_enqueue(&whimsy, "A pixie dust bottle");
    wiz_queue_enqueue(&whimsy, "A rainbow feather quill");

    // Display the enchanted queue
    printf("\nThe queue currently contains:\n");
    while (!wiz_queue_is_empty(&whimsy)) {
        const char *item = wiz_queue_dequeue(&whimsy);
        printf("%s\n", item);
    }

    // Try to enqueue one more item
    const char *new_item = "A talking toad";
    wiz_queue_enqueue(&whimsy, new_item);

    // Display the error message
    if (wiz_queue_is_full(&whimsy)) {
        printf("\nError: The ringbuffer is full.\n");
        printf("The talking toad '%s' was not added.\n", new_item);
    }

    return 0;
}