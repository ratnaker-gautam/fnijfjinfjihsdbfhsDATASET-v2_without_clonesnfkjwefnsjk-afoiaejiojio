//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define NUM_CONVEYORS 3
#define NUM_LOADER 2
#define NUM_PASSENGERS 5

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int front = 0, rear = 0;
sem_t empty;
sem_t full;
pthread_mutex_t mutex;

// Function to simulate adding baggage to the queue
void *passenger(void *arg) {
    int passenger_id = *(int *)arg;
    
    for (int i = 0; i < 2; i++) {
        Baggage baggage;
        baggage.id = passenger_id * 10 + i;  // Unique baggage id for each passenger
        baggage.weight = rand() % 20 + 1;  // Random weight between 1 to 20 kg

        printf("Passenger %d is adding baggage ID %d with weight %d kg\n", passenger_id, baggage.id, baggage.weight);

        sem_wait(&empty); // Wait until there's space in the queue
        pthread_mutex_lock(&mutex);  // Lock the queue

        // Add baggage to the queue
        baggageQueue[rear] = baggage;
        rear = (rear + 1) % MAX_BAGGAGE;

        pthread_mutex_unlock(&mutex); // Unlock the queue
        sem_post(&full); // Signal that there's new baggage

        sleep(rand() % 3); // Simulate time taken by passenger to arrive with baggage
    }

    return NULL;
}

// Function to simulate baggage loading onto the conveyor belt
void *loader(void *arg) {
    int loader_id = *(int *)arg;

    while (1) {
        sem_wait(&full); // Wait until there's baggage to load
        pthread_mutex_lock(&mutex); // Lock the queue

        // Remove baggage from the queue
        Baggage baggage = baggageQueue[front];
        front = (front + 1) % MAX_BAGGAGE;

        pthread_mutex_unlock(&mutex); // Unlock the queue
        sem_post(&empty); // Signal that there's space available

        printf("Loader %d is loading baggage ID %d with weight %d kg onto conveyor\n", loader_id, baggage.id, baggage.weight);
        sleep(2); // Simulate loading time
    }

    return NULL;
}

// Function to simulate the conveyor belt
void *conveyor(void *arg) {
    int conveyor_id = *(int *)arg;
    
    while (1) {
        printf("Conveyor %d is operating...\n", conveyor_id);
        sleep(5); // Simulate conveyor running
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t passengers[NUM_PASSENGERS];
    pthread_t loaders[NUM_LOADER];
    pthread_t conveyors[NUM_CONVEYORS];
    int passenger_id[NUM_PASSENGERS];
    int loader_id[NUM_LOADER];
    int conveyor_id[NUM_CONVEYORS];

    // Initialize semaphores and mutex
    sem_init(&empty, 0, MAX_BAGGAGE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create conveyor threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_id[i] = i + 1;
        pthread_create(&conveyors[i], NULL, conveyor, &conveyor_id[i]);
    }

    // Create loader threads
    for (int i = 0; i < NUM_LOADER; i++) {
        loader_id[i] = i + 1;
        pthread_create(&loaders[i], NULL, loader, &loader_id[i]);
    }

    // Create passenger threads
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passenger_id[i] = i + 1;
        pthread_create(&passengers[i], NULL, passenger, &passenger_id[i]);
    }

    // Join passenger threads
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        pthread_join(passengers[i], NULL);
    }

    // Cleanup resources
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}