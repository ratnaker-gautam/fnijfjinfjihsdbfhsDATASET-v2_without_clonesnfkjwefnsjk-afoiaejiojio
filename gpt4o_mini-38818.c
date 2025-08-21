//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10
#define MAX_BAGGAGE_QUEUE 5

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t mutex_queue;

int baggage_queue[MAX_BAGGAGE_QUEUE];
int front = 0, rear = 0;
int bags_in_queue = 0;

void* baggage_handler(void* id) {
    int handler_id = *((int*)id);
    
    while (1) {
        sem_wait(&full_slots); // Wait for a bag to be ready
        
        pthread_mutex_lock(&mutex_queue);
        int bag = baggage_queue[front];
        front = (front + 1) % MAX_BAGGAGE_QUEUE;
        bags_in_queue--;
        printf("Handler %d picking up bag %d\n", handler_id, bag);
        pthread_mutex_unlock(&mutex_queue);
        
        // Simulate baggage handling
        sleep(rand() % 3 + 1);
        
        printf("Handler %d finished handling bag %d\n", handler_id, bag);
        
        sem_post(&empty_slots); // Signal that a bag has been handled
    }
    return NULL;
}

void* baggage_producer(void* arg) {
    for (int i = 1; i <= NUM_BAGS; i++) {
        sem_wait(&empty_slots); // Wait for space in baggage queue

        pthread_mutex_lock(&mutex_queue);
        baggage_queue[rear] = i;
        rear = (rear + 1) % MAX_BAGGAGE_QUEUE;
        bags_in_queue++;
        printf("Produced bag %d\n", i);
        pthread_mutex_unlock(&mutex_queue);
        
        sem_post(&full_slots); // Signal that a new bag has arrived
        
        // Simulate the time taken to produce baggage
        sleep(rand() % 4 + 1);
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t producer;
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    // Initialize semaphores and mutex
    sem_init(&empty_slots, 0, MAX_BAGGAGE_QUEUE);  // Max empty slots
    sem_init(&full_slots, 0, 0);                   // No full slots initially
    pthread_mutex_init(&mutex_queue, NULL);
    
    // Create baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)&handler_ids[i]);
    }

    // Create baggage producer thread
    pthread_create(&producer, NULL, baggage_producer, NULL);
    
    // Join threads (not strictly necessary in this infinite loop example)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    pthread_join(producer, NULL);

    // Clean up
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&mutex_queue);

    return 0;
}