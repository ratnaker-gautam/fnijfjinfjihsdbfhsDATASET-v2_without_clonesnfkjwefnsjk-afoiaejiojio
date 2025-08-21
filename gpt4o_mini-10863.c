//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

sem_t emptySlots;
sem_t fullSlots;
pthread_mutex_t mutex;

int baggageQueue[MAX_BAGS];
int front = 0;
int rear = 0;

void *baggageHandler(void *arg);
void *conveyorBelt(void *arg);
void processBaggage(int baggageId);

int main() {
    pthread_t handlers[NUM_CONVEYORS];
    pthread_t conveyors[NUM_CONVEYORS];

    sem_init(&emptySlots, 0, MAX_BAGS);
    sem_init(&fullSlots, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Creating conveyor belts to simulate baggage handlers
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyors[i], NULL, conveyorBelt, (void *)(long)i);
        pthread_create(&handlers[i], NULL, baggageHandler, (void *)(long)i);
    }

    // Wait for conveyor threads to finish
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
        pthread_join(handlers[i], NULL);
    }

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mutex);

    return 0;
}

void *baggageHandler(void *arg) {
    long handlerId = (long)arg;

    while (1) {
        sem_wait(&fullSlots);
        pthread_mutex_lock(&mutex);
        
        int baggageId = baggageQueue[front];
        front = (front + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&emptySlots);

        processBaggage(baggageId);
        sleep(2); // Simulating processing time
    }
    return NULL;
}

void *conveyorBelt(void *arg) {
    long conveyorId = (long)arg;

    for (int i = 0; i < 20; i++) { // Simulating 20 bags produced
        sem_wait(&emptySlots);
        pthread_mutex_lock(&mutex);

        baggageQueue[rear] = i + (conveyorId * 100); // Unique baggage IDs
        rear = (rear + 1) % MAX_BAGS;
        
        printf("Conveyor %ld produced baggage ID: %d\n", conveyorId, i + (conveyorId * 100));

        pthread_mutex_unlock(&mutex);
        sem_post(&fullSlots);
        sleep(rand() % 3); // Simulating different production times
    }
    return NULL;
}

void processBaggage(int baggageId) {
    printf("Processing baggage ID: %d\n", baggageId);
}