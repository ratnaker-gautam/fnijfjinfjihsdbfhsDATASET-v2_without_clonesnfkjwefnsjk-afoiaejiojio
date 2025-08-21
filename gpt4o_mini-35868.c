//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 10
#define MAX_NAME 50

typedef struct {
    int bagId;
    char owner[MAX_NAME];
    char destination[MAX_NAME];
} Bag;

typedef struct {
    Bag queue[MAX_BAGS];
    int front;
    int rear;
} BaggageQueue;

void initializeQueue(BaggageQueue* q) {
    q->front = 0;
    q->rear = 0;
}

int isFull(BaggageQueue* q) {
    return ((q->rear + 1) % MAX_BAGS) == q->front;
}

int isEmpty(BaggageQueue* q) {
    return q->front == q->rear;
}

void enqueue(BaggageQueue* q, Bag bag) {
    if (!isFull(q)) {
        q->queue[q->rear] = bag;
        q->rear = (q->rear + 1) % MAX_BAGS;
    } else {
        printf("The baggage queue is full, brave knight!\n");
    }
}

Bag dequeue(BaggageQueue* q) {
    if (!isEmpty(q)) {
        Bag bag = q->queue[q->front];
        q->front = (q->front + 1) % MAX_BAGS;
        return bag;
    } else {
        Bag emptyBag = {-1, "", ""};
        printf("There are no bags to summon, fair wizard!\n");
        return emptyBag;
    }
}

void displayQueue(BaggageQueue* q) {
    if (!isEmpty(q)) {
        printf("Current bags in queue:\n");
        int i = q->front;
        while (i != q->rear) {
            printf("Bag ID: %d, Owner: %s, Destination: %s\n",
                   q->queue[i].bagId, q->queue[i].owner, q->queue[i].destination);
            i = (i + 1) % MAX_BAGS;
        }
    } else {
        printf("No bags in the queue, noble steward!\n");
    }
}

int main() {
    BaggageQueue queue;
    initializeQueue(&queue);
    
    // Simulating the arrival of bags
    srand(time(NULL));
    
    for (int i = 1; i <= 15; i++) {
        Bag newBag;
        newBag.bagId = i;
        sprintf(newBag.owner, "Knight_%d", rand() % 100 + 1);
        sprintf(newBag.destination, "Castle_%d", rand() % 10 + 1);
        printf("A new bag has arrived! ");
        printf("Owner: %s, Destination: %s\n", newBag.owner, newBag.destination);
        enqueue(&queue, newBag);
    }

    // Displaying the queue
    displayQueue(&queue);
    
    // Processing the bags for boarding
    printf("\nCommencing the baggage handling by the royal handlers!\n");
    while (!isEmpty(&queue)) {
        Bag bag = dequeue(&queue);
        if (bag.bagId != -1) {
            printf("The wise dragon has taken the bag (ID: %d) of %s towards %s!\n",
                   bag.bagId, bag.owner, bag.destination);
        }
    }

    printf("\nAll bags have been handled, fair knights and wizards!\n");

    return 0;
}