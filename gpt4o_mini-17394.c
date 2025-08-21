//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 5
#define NUM_BAGGAGE_HANDLERS 3

typedef struct {
    int id;
    int weight;
    char destination[50];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int front;
    int rear;
    int count;
} BagQueue;

BagQueue queue;
pthread_mutex_t queueMutex = PTHREAD_MUTEX_INITIALIZER;

void initializeQueue() {
    queue.front = 0;
    queue.rear = -1;
    queue.count = 0;
}

int isFull() {
    return (queue.count == MAX_BAGS);
}

int isEmpty() {
    return (queue.count == 0);
}

void enqueue(Bag bag) {
    if (!isFull()) {
        queue.rear = (queue.rear + 1) % MAX_BAGS;
        queue.bags[queue.rear] = bag;
        queue.count++;
    } else {
        printf("Queue is full! Bag with ID %d cannot be added.\n", bag.id);
    }
}

Bag dequeue() {
    Bag bag = { -1, 0, "" }; // Create a placeholder bag
    if (!isEmpty()) {
        bag = queue.bags[queue.front];
        queue.front = (queue.front + 1) % MAX_BAGS;
        queue.count--;
    } else {
        printf("Queue is empty! No bags to remove.\n");
    }
    return bag;
}

void* baggageHandler(void* arg) {
    int handlerID = *(int*)arg;
    while (1) {
        pthread_mutex_lock(&queueMutex);
        if (!isEmpty()) {
            Bag bag = dequeue();
            pthread_mutex_unlock(&queueMutex);
            printf("Handler %d is processing Bag ID: %d, Weight: %dkg, Destination: %s\n",
                   handlerID, bag.id, bag.weight, bag.destination);
            sleep(rand() % 3);  // Simulate processing time
        } else {
            pthread_mutex_unlock(&queueMutex);
            printf("Handler %d: No bags to process, waiting...\n", handlerID);
            sleep(1); // Wait before checking again
        }
    }
    return NULL;
}

void* bagProducer(void* arg) {
    int counter = 0;
    while (1) {
        Bag newBag;
        newBag.id = counter++;
        newBag.weight = rand() % 50 + 1; // Random weight between 1 and 50
        snprintf(newBag.destination, 50, "Destination_%d", rand() % 100);

        pthread_mutex_lock(&queueMutex);
        enqueue(newBag);
        pthread_mutex_unlock(&queueMutex);
        printf("Produced Bag ID: %d, Weight: %dkg, Destination: %s\n",
               newBag.id, newBag.weight, newBag.destination);
        sleep(rand() % 2); // Random delay for bag creation
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t producers, handlers[NUM_BAGGAGE_HANDLERS];
    initializeQueue();

    // Create a baggage producer
    pthread_create(&producers, NULL, bagProducer, NULL);

    // Create baggage handler threads
    int handlerIDs[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIDs[i] = i + 1; // Unique handler ID
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIDs[i]);
    }

    // Join threads (in this example, we will let them run indefinitely)
    pthread_join(producers, NULL);
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    return 0;
}