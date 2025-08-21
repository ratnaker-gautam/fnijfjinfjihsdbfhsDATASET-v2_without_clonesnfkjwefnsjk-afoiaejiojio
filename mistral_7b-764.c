//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#define MAX_QUEUE_SIZE 10

typedef struct {
    int id;
    int weight;
} Bag;

typedef struct {
    Bag queue[MAX_QUEUE_SIZE];
    int front;
    int rear;
} CircularQueue;

CircularQueue cq;

void initializeQueue() {
    cq.front = 0;
    cq.rear = -1;
}

int isFull() {
    return (cq.rear + 1) % MAX_QUEUE_SIZE == cq.front;
}

void enqueue(Bag bag) {
    if (isFull()) {
        printf("Error: Queue is full.\n");
        return;
    }

    cq.queue[++cq.rear] = bag;
}

Bag dequeue() {
    if (cq.rear == -1) {
        printf("Error: Queue is empty.\n");
        Bag emptyBag = {0, 0};
        return emptyBag;
    }

    return cq.queue[cq.front++];
}

void printQueue() {
    if (cq.rear == -1) {
        printf("Error: Queue is empty.\n");
        return;
    }

    for (int i = cq.front; i <= cq.rear; i++) {
        printf("Bag %d (%d kg)\n", cq.queue[i].id, cq.queue[i].weight);
    }
}

void simulateBaggageHandling() {
    initializeQueue();

    // Add bags to the queue
    enqueue((Bag){1, 5});
    enqueue((Bag){2, 3});
    enqueue((Bag){3, 8});
    enqueue((Bag){4, 10});

    // Handle bags until the queue is empty
    while (!isFull() && cq.rear != -1) {
        Bag currentBag = dequeue();
        int weightLimit = 50; // Assume each belt can handle a maximum of 50 kg

        if (currentBag.weight <= weightLimit) {
            printf("Belt handled bag %d (%d kg)\n", currentBag.id, currentBag.weight);
        } else {
            printf("Belt cannot handle bag %d (%d kg), returning to queue.\n", currentBag.id, currentBag.weight);
            enqueue(currentBag);
        }
    }

    printQueue();
}

int main() {
    simulateBaggageHandling();
    return 0;
}