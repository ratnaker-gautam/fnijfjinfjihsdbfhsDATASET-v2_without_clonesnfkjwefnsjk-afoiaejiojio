//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_HANDLERS 3
#define BAG_ARRIVAL_TIME 2 // Time in seconds for new baggage to arrive
#define HANDLING_TIME 3 // Time in seconds to handle a bag

typedef struct {
    int bags[MAX_BAGS];
    int front, rear, count;
} BaggageQueue;

BaggageQueue queue;
pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t bag_arrival = PTHREAD_COND_INITIALIZER;

// Initializes the baggage queue
void initQueue() {
    queue.front = 0;
    queue.rear = -1;
    queue.count = 0;
}

// Adds a bag to the queue
bool enqueue(int bag) {
    if (queue.count == MAX_BAGS) {
        return false; // Queue is full
    }
    queue.rear = (queue.rear + 1) % MAX_BAGS;
    queue.bags[queue.rear] = bag;
    queue.count++;
    return true;
}

// removes a bag from the queue
int dequeue() {
    if (queue.count == 0) {
        return -1; // Queue is empty
    }
    int bag = queue.bags[queue.front];
    queue.front = (queue.front + 1) % MAX_BAGS;
    queue.count--;
    return bag;
}

// Function for baggage handlers
void* baggage_handler(void* id) {
    long handler_id = (long)id;

    while (true) {
        pthread_mutex_lock(&queue_mutex);
        while (queue.count == 0) {
            pthread_cond_wait(&bag_arrival, &queue_mutex);
        }

        int bag = dequeue();
        pthread_mutex_unlock(&queue_mutex);

        if (bag != -1) {
            printf("Handler %ld handling bag %d\n", handler_id, bag);
            sleep(HANDLING_TIME);
            printf("Handler %ld finished handling bag %d\n", handler_id, bag);
        }
    }

    return NULL;
}

// Function to simulate bag arrivals
void* bag_arrival_simulator(void* args) {
    int bag_number = 0;

    while (true) {
        sleep(BAG_ARRIVAL_TIME);

        pthread_mutex_lock(&queue_mutex);
        if (enqueue(bag_number)) {
            printf("Bag %d arrived!\n", bag_number);
            pthread_cond_signal(&bag_arrival);
        } else {
            printf("Queue full! Bag %d could not be added.\n", bag_number);
        }
        pthread_mutex_unlock(&queue_mutex);

        bag_number++;
    }

    return NULL;
}

int main() {
    pthread_t handlers[NUM_HANDLERS];
    pthread_t simulator;

    initQueue();

    // Create baggage handler threads
    for (long i = 0; i < NUM_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)i);
    }

    // Create baggage arrival simulator thread
    pthread_create(&simulator, NULL, bag_arrival_simulator, NULL);

    // Wait for threads to finish (will run indefinitely)
    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    pthread_join(simulator, NULL);

    return 0;
}