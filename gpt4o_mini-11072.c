//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define MAX_WAIT_TIME 5

typedef struct {
    int bag_id;
    int conveyor_id;
} Baggage;

Baggage baggage_queue[MAX_BAGS];
int queue_count = 0;

pthread_mutex_t queue_lock;
sem_t empty;
sem_t full;

void* baggage_producer(void* args) {
    int bag_id = 1;
    while (1) {
        sleep(rand() % MAX_WAIT_TIME); // Simulate arrival time
        sem_wait(&empty); // Wait for empty slot in queue
        pthread_mutex_lock(&queue_lock); // Lock the queue
        baggage_queue[queue_count].bag_id = bag_id++;
        baggage_queue[queue_count].conveyor_id = -1; // Not assigned yet
        printf("Producer: Bag %d has arrived at the airport.\n", baggage_queue[queue_count].bag_id);
        queue_count++;
        pthread_mutex_unlock(&queue_lock); // Unlock the queue
        sem_post(&full); // Signal that there is a new bag
    }
    return NULL;
}

void* baggage_conveyor(void* args) {
    int conveyor_id = *(int*)args;
    while (1) {
        sem_wait(&full); // Wait for a bag to process
        pthread_mutex_lock(&queue_lock); // Lock the queue
        if (queue_count > 0) {
            Baggage bag = baggage_queue[0];
            for (int i = 1; i < queue_count; i++) {
                baggage_queue[i - 1] = baggage_queue[i]; // Shift the queue
            }
            queue_count--;
            printf("Conveyor %d: Processing bag %d.\n", conveyor_id, bag.bag_id);
            bag.conveyor_id = conveyor_id; // Mark bag as processed
            sleep(rand() % MAX_WAIT_TIME); // Simulate processing time
            printf("Conveyor %d: Bag %d has been processed.\n", conveyor_id, bag.bag_id);
        }
        pthread_mutex_unlock(&queue_lock); // Unlock the queue
        sem_post(&empty); // Signal that there is an empty slot
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t producer_thread;
    pthread_t conveyor_threads[NUM_CONVEYORS];
    int conveyor_ids[NUM_CONVEYORS];

    pthread_mutex_init(&queue_lock, NULL);
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);

    pthread_create(&producer_thread, NULL, baggage_producer, NULL);

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_ids[i] = i + 1; // Conveyor IDs start from 1
        pthread_create(&conveyor_threads[i], NULL, baggage_conveyor, &conveyor_ids[i]);
    }

    // Join the threads (This is just to keep the main function running)
    pthread_join(producer_thread, NULL);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyor_threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&queue_lock);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}