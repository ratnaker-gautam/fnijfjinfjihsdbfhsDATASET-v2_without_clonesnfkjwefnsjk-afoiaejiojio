//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BAGS 100
#define MAX_NAME_LEN 20

typedef struct {
    int status; // 0: Arrived, 1: Processing, 2: Ready for Pickup
    char name[MAX_NAME_LEN];
} Bag;

typedef struct {
    int front, rear;
    Bag queue[MAX_BAGS];
} CircularQueue;

void initQueue(CircularQueue *q) {
    q->front = q->rear = -1;
}

bool isFull(CircularQueue *q) {
    if (q->rear >= MAX_BAGS - 1) {
        return true;
    }
    if (q->front > q->rear) {
        return (q->rear + MAX_BAGS - q->front < MAX_BAGS);
    }
    return (q->rear - q->front + 1 >= MAX_BAGS);
}

bool enqueue(CircularQueue *q, Bag bag) {
    if (isFull(q)) {
        printf("Queue is full!\n");
        return false;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    strcpy(q->queue[q->rear].name, bag.name);
    q->queue[q->rear].status = bag.status;
    return true;
}

Bag dequeue(CircularQueue *q) {
    Bag bag;
    if (q->front == -1 || q->rear == -1) {
        printf("Queue is empty!\n");
        return (Bag){-1, ""};
    }
    bag = q->queue[q->front];
    if (q->front < MAX_BAGS - 1) {
        q->front++;
    } else {
        q->front = 0;
    }
    if (q->rear > q->front) {
        q->rear--;
    }
    return bag;
}

int main() {
    CircularQueue bags;
    initQueue(&bags);

    for (int i = 0; i < 10; i++) {
        Bag newBag = {i, ""};
        if (!enqueue(&bags, newBag)) {
            printf("Error: Unable to add bag %d to the queue!\n", i);
            continue;
        }
        printf("Bag %d added to the queue.\n", i);
    }

    for (int i = 0; i < 10; i++) {
        Bag currentBag = dequeue(&bags);
        int status = currentBag.status;
        printf("Bag %s (status: %d) dequeued.\n", currentBag.name, status);

        if (status == 0) { // Arrived
            printf("Processing bag %s.\n", currentBag.name);
            currentBag.status = 1;
            if (!enqueue(&bags, currentBag)) {
                printf("Error: Unable to add bag %s back to the queue!\n", currentBag.name);
            }
        } else if (status == 1) { // Processing
            printf("Bag %s is ready for pickup.\n", currentBag.name);
        }
    }

    return 0;
}