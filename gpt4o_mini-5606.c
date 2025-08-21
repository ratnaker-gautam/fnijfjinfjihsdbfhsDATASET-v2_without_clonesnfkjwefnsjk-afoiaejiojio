//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 100
#define BAGGAGE_BUFFER 5

typedef struct {
    int id;
    char owner[50];
    int stage; // 0: Waiting, 1: Checked-In, 2: Loading, 3: In-Flight, 4: Arrived
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int front;
    int rear;
} BaggageQueue;

BaggageQueue queue;

void initQueue() {
    queue.front = queue.rear = 0;
}

int isQueueEmpty() {
    return queue.front == queue.rear;
}

int isQueueFull() {
    return (queue.rear + 1) % MAX_BAGS == queue.front;
}

void enqueue(Baggage bag) {
    if (isQueueFull()) {
        printf("Queue is full! Cannot add more baggage.\n");
        return;
    }
    queue.bags[queue.rear] = bag;
    queue.rear = (queue.rear + 1) % MAX_BAGS;
}

Baggage dequeue() {
    if (isQueueEmpty()) {
        printf("Queue is empty! No baggage to process.\n");
        Baggage emptyBag = {0, "", -1};
        return emptyBag;
    }
    Baggage bag = queue.bags[queue.front];
    queue.front = (queue.front + 1) % MAX_BAGS;
    return bag;
}

void printQueueStatus() {
    printf("Current Queue Status:\n");
    for (int i = queue.front; i != queue.rear; i = (i + 1) % MAX_BAGS) {
        printf("Baggage ID: %d, Owner: %s, Stage: %d\n",
               queue.bags[i].id, queue.bags[i].owner, queue.bags[i].stage);
    }
}

void updateBaggageStage(Baggage *bag) {
    if (bag->stage < 4) {
        bag->stage++;
    }
}

void simulateBaggageHandling() {
    printf("Starting baggage handling simulation...\n");
    while (!isQueueEmpty()) {
        Baggage bag = dequeue();
        printf("Processing Baggage ID: %d for %s\n", bag.id, bag.owner);
        for (int i = 0; i < BAGGAGE_BUFFER; ++i) {
            sleep(1);
            updateBaggageStage(&bag);
            printf("Current Stage of Baggage ID %d: %d\n", bag.id, bag.stage);
        }
        printf("Baggage ID: %d has completed the handling process.\n", bag.id);
    }
}

int main() {
    initQueue();
    Baggage bag1 = {1, "Alice", 0};
    Baggage bag2 = {2, "Bob", 0};
    Baggage bag3 = {3, "Charlie", 0};

    enqueue(bag1);
    enqueue(bag2);
    enqueue(bag3);

    printQueueStatus();

    simulateBaggageHandling();
    
    printQueueStatus();

    return 0;
}