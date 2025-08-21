//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE 10
#define MAX_CAPACITY 5
#define NUM_CONVEYORS 3

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

int baggageQueue[NUM_BAGGAGE];
int front = 0;
int rear = 0;
int count = 0;

void* producer(void* args) {
    int baggage_id;
    for (baggage_id = 1; baggage_id <= NUM_BAGGAGE; baggage_id++) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        baggageQueue[rear] = baggage_id;
        rear = (rear + 1) % NUM_BAGGAGE;
        count++;
        printf("Producer: Baggage %d has been added to the conveyor.\n", baggage_id);

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        sleep(rand() % 2 + 1);
    }
    return NULL;
}

void* consumer(void* args) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int baggage_id = baggageQueue[front];
        front = (front + 1) % NUM_BAGGAGE;
        count--;
        printf("Consumer: Baggage %d has been picked up from the conveyor.\n", baggage_id);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        sleep(rand() % 3 + 1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t producers[NUM_CONVEYORS];
    pthread_t consumers[NUM_CONVEYORS];

    sem_init(&empty, 0, MAX_CAPACITY); // Initialize empty semaphore with maximum capacity
    sem_init(&full, 0, 0);              // Initialize full semaphore to 0
    pthread_mutex_init(&mutex, NULL);   // Initialize the mutex

    // Create Producer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&producers[i], NULL, producer, NULL);
    }

    // Create Consumer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&consumers[i], NULL, consumer, NULL);
    }

    // Wait for all Producer threads to finish
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for all Consumer threads to finish
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(consumers[i], NULL);
    }

    printf("All baggage has been processed. Good job, team!\n");

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}