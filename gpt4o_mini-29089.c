//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_BAGGAGE_HANDLERS 3

// Structure to represent the baggage
typedef struct {
    int id;
    char name[30];
    int isChecked;
} Bag;

// Global variables for baggage handling
Bag baggageQueue[MAX_BAGS];
int front = 0, rear = 0, count = 0;
sem_t empty;
sem_t full;

// Function to simulate checking in a bag
void checkInBag(int id, const char* name) {
    Bag bag;
    bag.id = id;
    strcpy(bag.name, name);
    bag.isChecked = 0;

    sem_wait(&empty);
    
    baggageQueue[rear] = bag;
    rear = (rear + 1) % MAX_BAGS;
    count++;
    
    printf("Checked in bag: %d - %s\n", bag.id, bag.name);
    
    sem_post(&full);
}

// Function to simulate the baggage handler's work
void* baggageHandler(void* arg) {
    int handlerId = *((int*)arg);
    
    while (1) {
        sem_wait(&full);
        
        Bag bag = baggageQueue[front];
        front = (front + 1) % MAX_BAGS;
        count--;

        printf("Handler %d is processing bag: %d - %s\n", handlerId, bag.id, bag.name);
        sleep(1); // Simulating time taken to process a bag

        bag.isChecked = 1;
        printf("Handler %d has completed bag: %d - %s\n", handlerId, bag.id, bag.name);
        
        sem_post(&empty);
    }
    
    return NULL;
}

// Function to simulate the baggage arrival
void arriveBags() {
    for (int i = 1; i <= 10; i++) {
        char bagName[30];
        sprintf(bagName, "Bag_%d", i);
        checkInBag(i, bagName);
        sleep(1); // Simulate time between checks
    }
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    int handlerIds[NUM_BAGGAGE_HANDLERS];
    
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);

    // Creating baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }

    // Simulating the arrival of bags
    arriveBags();
    
    // Joining threads (in a real simulation, we would want a graceful shutdown)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    sem_destroy(&empty);
    sem_destroy(&full);
    
    return 0;
}