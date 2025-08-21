//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_FLIGHTS 3

typedef struct {
    int id;
    char passenger_name[30];
    char destination[30];
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
    sem_t sem;
} BaggageQueue;

BaggageQueue queue;

void* check_in(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        Baggage bag;
        bag.id = i + 1;
        snprintf(bag.passenger_name, sizeof(bag.passenger_name), "Passenger_%d", i + 1);
        snprintf(bag.destination, sizeof(bag.destination), "Flight_%d", rand() % NUM_FLIGHTS + 1);

        sem_wait(&queue.sem);
        if (queue.count < MAX_BAGS) {
            queue.bags[queue.count] = bag;
            queue.count++;
            printf("Checked in bag ID %d for %s to %s\n", bag.id, bag.passenger_name, bag.destination);
        } else {
            printf("Baggage queue is full. Unable to check in bag ID %d.\n", bag.id);
        }
        sem_post(&queue.sem);
        sleep(rand() % 2); // simulate time delay between check-ins
    }
    return NULL;
}

void* load_baggage(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&queue.sem);
        if (queue.count > 0) {
            Baggage bag = queue.bags[--queue.count];
            printf("Loading bag ID %d for %s to %s onto the plane.\n", bag.id, bag.passenger_name, bag.destination);
        } else {
            printf("No bags to load.\n");
        }
        sem_post(&queue.sem);
        sleep(rand() % 2); // simulate time delay while loading
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for randomness
    queue.count = 0;
    sem_init(&queue.sem, 0, 1);

    pthread_t checkInThread;
    pthread_t loadBaggageThread;

    // Create threads for checking in and loading baggage
    pthread_create(&checkInThread, NULL, check_in, NULL);
    pthread_create(&loadBaggageThread, NULL, load_baggage, NULL);

    // Wait for both threads to finish
    pthread_join(checkInThread, NULL);
    pthread_join(loadBaggageThread, NULL);

    // Clean up
    sem_destroy(&queue.sem);

    printf("Baggage handling simulation completed.\n");
    return 0;
}