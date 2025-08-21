//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 10
#define BAG_DELAY 2  // Delay in seconds (time taken for bag handling)
#define NUM_CONVEYORS 3

typedef struct {
    int id;
    char owner[50];  // Owner name
    int weight;      // Weight of the bag
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int front;
    int rear;
    int count;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
} ConveyorBelt;

ConveyorBelt conveyor = { .front = 0, .rear = 0, .count = 0, .lock = PTHREAD_MUTEX_INITIALIZER,
                          .not_empty = PTHREAD_COND_INITIALIZER };

void init_conveyor(ConveyorBelt *cb) {
    cb->front = 0;
    cb->rear = 0;
    cb->count = 0;
}

void add_bag(ConveyorBelt *cb, Baggage bag) {
    pthread_mutex_lock(&cb->lock);
    
    if (cb->count < MAX_BAGS) {
        cb->bags[cb->rear] = bag;
        cb->rear = (cb->rear + 1) % MAX_BAGS;
        cb->count++;
        printf("Bag %d added to the conveyor. Owner: %s, Weight: %d kg\n", bag.id, bag.owner, bag.weight);
        pthread_cond_signal(&cb->not_empty);
    } else {
        printf("Conveyor is full! Bag %d is not added.\n", bag.id);
    }

    pthread_mutex_unlock(&cb->lock);
}

Baggage remove_bag(ConveyorBelt *cb) {
    Baggage bag;
    pthread_mutex_lock(&cb->lock);

    while (cb->count == 0) {
        pthread_cond_wait(&cb->not_empty, &cb->lock);
    }

    bag = cb->bags[cb->front];
    cb->front = (cb->front + 1) % MAX_BAGS;
    cb->count--;

    pthread_mutex_unlock(&cb->lock);
    
    return bag;
}

void *conveyor_belt_worker(void *arg) {
    while (1) {
        Baggage bag = remove_bag(&conveyor);
        printf("Processing bag %d... Owner: %s, Weight: %d kg\n", bag.id, bag.owner, bag.weight);
        sleep(BAG_DELAY);
        printf("Bag %d processed and sent to destination.\n", bag.id);
    }
}

void *baggage_handler(void *arg) {
    int id = 1;
    while (id <= 20) {
        // Simulate generating random bag details
        Baggage bag;
        bag.id = id;
        snprintf(bag.owner, sizeof(bag.owner), "Owner_%d", id);
        bag.weight = rand() % 20 + 1;  // Random weight between 1 and 20 kg

        add_bag(&conveyor, bag);
        id++;
        sleep(1);  // Simulate arrival delay of each bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    init_conveyor(&conveyor);

    pthread_t conveyor_thread;
    pthread_t handler_thread;

    pthread_create(&conveyor_thread, NULL, conveyor_belt_worker, NULL);
    pthread_create(&handler_thread, NULL, baggage_handler, NULL);

    pthread_join(handler_thread, NULL);
    
    // Only terminate the conveyor worker thread after handler is done
    pthread_cancel(conveyor_thread);
    pthread_join(conveyor_thread, NULL);

    pthread_mutex_destroy(&conveyor.lock);
    pthread_cond_destroy(&conveyor.not_empty);

    return 0;
}