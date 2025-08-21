//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 10
#define BAG_SIZE 20

typedef struct {
    char bags[MAX_BAGS][BAG_SIZE];
    int front;
    int rear;
} Queue;

void initializeQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

bool isFull(Queue *q) {
    return (q->rear + 1) % MAX_BAGS == q->front;
}

bool isEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, char *bag) {
    if (isFull(q)) {
        printf("Queue is full! Cannot add bag: %s\n", bag);
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->rear = (q->rear + 1) % MAX_BAGS;
    strcpy(q->bags[q->rear], bag);
    printf("Bag added: %s\n", bag);
}

void dequeue(Queue *q) {
    if (isEmpty(q)) {
        printf("Queue is empty! No bags to process.\n");
        return;
    }
    printf("Processing bag: %s\n", q->bags[q->front]);
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_BAGS;
    }
}

void displayQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("No bags in queue.\n");
        return;
    }
    printf("Current bags in queue:\n");
    int i = q->front;
    while (true) {
        printf("%s ", q->bags[i]);
        if (i == q->rear) {
            break;
        }
        i = (i + 1) % MAX_BAGS;
    }
    printf("\n");
}

void simulateBaggageHandling() {
    Queue baggageQueue;
    initializeQueue(&baggageQueue);

    char bags[][BAG_SIZE] = {
        "Suitcase1",
        "Backpack2",
        "DuffleBag3",
        "HandBag4",
        "Guitar5",
        "Camera6",
        "SkiBag7",
        "Tent8",
        "Umbrella9",
        "GolfBag10"
    };

    int numBags = sizeof(bags) / BAG_SIZE;

    for (int i = 0; i < numBags; ++i) {
        enqueue(&baggageQueue, bags[i]);
        displayQueue(&baggageQueue);
        sleep(1); // Simulate delay in baggage arrival
    }

    printf("\nProcessing all bags...\n");
    for (int i = 0; i < numBags; ++i) {
        dequeue(&baggageQueue);
        displayQueue(&baggageQueue);
        sleep(1); // Simulate delay in baggage processing
    }
}

int main() {
    printf("Welcome to the Airport Baggage Handling Simulation\n");
    simulateBaggageHandling();
    return 0;
}