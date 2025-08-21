//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define MAX_BAGS 10
#define NUM_BAGS_TO_PROCESS 30

sem_t sem_empty;
sem_t sem_full;

int baggage_queue[MAX_BAGS];
int front = 0, rear = 0, count = 0;

void* baggage_handler(void* arg) {
    int handler_id = *(int*)arg;

    for (int i = 0; i < NUM_BAGS_TO_PROCESS / NUM_BAGGAGE_HANDLERS; i++) {
        sem_wait(&sem_full);

        // Process baggage
        int bag_id = baggage_queue[front];
        front = (front + 1) % MAX_BAGS;
        count--;

        printf("Handler %d processing bag %d\n", handler_id, bag_id);
        sleep(rand() % 3 + 1);  // Simulate processing time

        sem_post(&sem_empty);
    }

    return NULL;
}

void* baggage_producer(void* arg) {
    for (int i = 1; i <= NUM_BAGS_TO_PROCESS; i++) {
        sem_wait(&sem_empty);

        // Add baggage to the queue
        baggage_queue[rear] = i;
        rear = (rear + 1) % MAX_BAGS;
        count++;

        printf("Produced bag %d\n", i);
        sleep(rand() % 2 + 1);  // Simulate production time

        sem_post(&sem_full);
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t producer;
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    sem_init(&sem_empty, 0, MAX_BAGS);
    sem_init(&sem_full, 0, 0);

    // Start baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    // Start baggage producer
    pthread_create(&producer, NULL, baggage_producer, NULL);

    // Wait for all threads to finish
    pthread_join(producer, NULL);
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    sem_destroy(&sem_empty);
    sem_destroy(&sem_full);

    printf("All bags processed successfully!\n");
    return 0;
}