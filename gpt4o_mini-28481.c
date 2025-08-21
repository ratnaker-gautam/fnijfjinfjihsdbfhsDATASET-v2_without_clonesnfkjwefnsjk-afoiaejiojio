//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE 5
#define NUM_CONVEYORS 3
#define MAX_BAGS_ON_CONVEYOR 2

sem_t empty;
sem_t full;
pthread_mutex_t mutex;
int baggage_queue[NUM_BAGGAGE];
int front = 0, rear = 0, count = 0;

void* baggage_producer(void* param) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        sleep(rand() % 3); // simulate time taken to produce a bag
        int bag_id = i + 1; // bag ID starts from 1
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        baggage_queue[rear] = bag_id;
        rear = (rear + 1) % NUM_BAGGAGE;
        count++;

        printf("Produced baggage ID: %d\n", bag_id);

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
    }
    return NULL;
}

void* baggage_consumer(void* param) {
    int conveyor_id = *(int*)param;
    
    while (count < NUM_BAGGAGE) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        int bag_id = baggage_queue[front];
        front = (front + 1) % NUM_BAGGAGE;
        count--;

        printf("Conveyor %d is processing baggage ID: %d\n", conveyor_id, bag_id);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        sleep(rand() % 3); // simulate time taken to process a bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    sem_init(&empty, 0, MAX_BAGS_ON_CONVEYOR);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t producer_thread;
    pthread_t consumer_threads[NUM_CONVEYORS];
    int conveyor_ids[NUM_CONVEYORS];

    // Create producer thread
    pthread_create(&producer_thread, NULL, baggage_producer, NULL);

    // Create consumer threads (conveyors)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_ids[i] = i + 1;
        pthread_create(&consumer_threads[i], NULL, baggage_consumer, &conveyor_ids[i]);
    }

    // Join producer thread
    pthread_join(producer_thread, NULL);

    // Join consumer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(consumer_threads[i], NULL);
    }

    // Clean up
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("All baggage processed successfully!\n");

    return 0;
}