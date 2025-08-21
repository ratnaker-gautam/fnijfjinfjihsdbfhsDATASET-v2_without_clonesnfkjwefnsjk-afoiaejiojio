//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 2

sem_t empty_slots;       // Semaphore for empty slots in the baggage handlers
sem_t full_slots;        // Semaphore for filled slots in the baggage handlers
pthread_mutex_t lock;    // Mutex for critical section access

typedef struct {
    int bag_id;
    char destination[20];
} Baggage;

Baggage baggage_handler[MAX_BAGS];
int front = 0, rear = 0;

void *baggage_producer(void *arg) {
    while (1) {
        sleep(rand() % 3 + 1); // Random wait time to simulate baggage arrival

        Baggage new_bag;
        new_bag.bag_id = rand() % 1000; // Unique bag id
        snprintf(new_bag.destination, sizeof(new_bag.destination), "Dest_%d", rand() % 100);

        sem_wait(&empty_slots);
        pthread_mutex_lock(&lock);

        baggage_handler[rear] = new_bag;
        rear = (rear + 1) % MAX_BAGS;
        printf("[PRODUCER] Produced: Bag ID %d to %s\n", new_bag.bag_id, new_bag.destination);
        
        pthread_mutex_unlock(&lock);
        sem_post(&full_slots);
    }
}

void *baggage_consumer(void *arg) {
    while (1) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&lock);

        Baggage bag = baggage_handler[front];
        front = (front + 1) % MAX_BAGS;
        printf("[CONSUMER] Consumed: Bag ID %d from %s\n", bag.bag_id, bag.destination);
        
        pthread_mutex_unlock(&lock);
        sem_post(&empty_slots);
        
        sleep(rand() % 3 + 1); // Random wait time to simulate processing time
    }
}

int main() {
    srand(time(NULL));

    // Initialize semaphores
    sem_init(&empty_slots, 0, MAX_BAGS);  // All slots are empty at the start
    sem_init(&full_slots, 0, 0);           // No filled slots at the start
    pthread_mutex_init(&lock, NULL);

    pthread_t producers[NUM_CONVEYORS], consumers[NUM_CONVEYORS];

    // Create producer and consumer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&producers[i], NULL, baggage_producer, NULL);
        pthread_create(&consumers[i], NULL, baggage_consumer, NULL);
    }

    // Join threads (This won't be reached as the threads run indefinitely)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&lock);
    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);

    return 0;
}