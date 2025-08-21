//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_FLIGHTS 5

typedef struct {
    int id;
    char destination[50];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int count;
    pthread_mutex_t lock;
} BaggageHandler;

BaggageHandler handler;
pthread_cond_t bagArrived = PTHREAD_COND_INITIALIZER;

void* bagArriving(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        usleep(rand() % 1000000); // simulate time taken for a bag to arrive
        Bag newBag = { .id = i + 1 };
        snprintf(newBag.destination, sizeof(newBag.destination), "Flight %d", rand() % MAX_FLIGHTS + 1);

        pthread_mutex_lock(&handler.lock);
        if (handler.count < MAX_BAGS) {
            handler.bags[handler.count++] = newBag;
            printf("Bag %d arrived for %s\n", newBag.id, newBag.destination);
            pthread_cond_signal(&bagArrived);
        } else {
            printf("All baggage slots filled. Waiting to dispatch.\n");
        }
        pthread_mutex_unlock(&handler.lock);
    }
    return NULL;
}

void* bagDispatching(void* arg) {
    while (1) {
        pthread_mutex_lock(&handler.lock);
        while (handler.count == 0) {
            pthread_cond_wait(&bagArrived, &handler.lock);
        }

        Bag dispatchBag = handler.bags[--handler.count];
        pthread_mutex_unlock(&handler.lock);
        
        // Simulate baggage dispatch time
        printf("Dispatching Bag %d to %s\n", dispatchBag.id, dispatchBag.destination);
        usleep(rand() % 2000000); // simulate time taken to dispatch a bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    handler.count = 0;
    pthread_mutex_init(&handler.lock, NULL);

    pthread_t arrivalThread, dispatchThread;

    pthread_create(&arrivalThread, NULL, bagArriving, NULL);
    pthread_create(&dispatchThread, NULL, bagDispatching, NULL);

    pthread_join(arrivalThread, NULL);
    pthread_cancel(dispatchThread);

    pthread_mutex_destroy(&handler.lock);
    return 0;
}