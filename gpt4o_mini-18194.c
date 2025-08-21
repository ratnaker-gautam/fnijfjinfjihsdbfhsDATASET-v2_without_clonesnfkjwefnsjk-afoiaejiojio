//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGGAGE 10
#define NUM_WORKERS 3
#define NUM_BAGS_TO_PROCESS 20

typedef struct {
    int id;
    int bags_processed;
} Worker;

sem_t baggage_semaphore;
int baggage_queue[MAX_BAGGAGE];
int queue_front = 0;
int queue_rear = -1;
int current_bags = 0;

void *worker_function(void *arg) {
    Worker *worker = (Worker *)arg;

    while (worker->bags_processed < NUM_BAGS_TO_PROCESS) {
        sem_wait(&baggage_semaphore);

        if (current_bags > 0) {
            // Process a bag
            int bag = baggage_queue[queue_front];
            queue_front = (queue_front + 1) % MAX_BAGGAGE;
            current_bags--;
            worker->bags_processed++;
            printf("Worker %d processed bag %d (Total bags processed: %d)\n", worker->id, bag, worker->bags_processed);
        }

        sem_post(&baggage_semaphore);
        usleep(rand() % 100000); // Simulate time taken to process a bag
    }
    return NULL;
}

void *baggage_arrival(void *arg) {
    for (int i = 1; i <= NUM_BAGS_TO_PROCESS; i++) {
        sem_wait(&baggage_semaphore);

        // Add a new bag to the queue
        if (current_bags < MAX_BAGGAGE) {
            queue_rear = (queue_rear + 1) % MAX_BAGGAGE;
            baggage_queue[queue_rear] = i;
            current_bags++;
            printf("Bag %d arrived in baggage queue.\n", i);
        } else {
            printf("Baggage queue is full! Bag %d cannot be added.\n", i);
        }

        sem_post(&baggage_semaphore);
        usleep(rand() % 150000); // Simulate time between bag arrivals
    }
    return NULL;
}

int main() {
    pthread_t workers[NUM_WORKERS];
    pthread_t baggage_thread;
    Worker worker_data[NUM_WORKERS];

    // Initialize semaphore
    sem_init(&baggage_semaphore, 0, 1);

    // Create worker threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        worker_data[i].id = i + 1;
        worker_data[i].bags_processed = 0;
        pthread_create(&workers[i], NULL, worker_function, (void *)&worker_data[i]);
    }

    // Create baggage arrival thread
    pthread_create(&baggage_thread, NULL, baggage_arrival, NULL);

    // Wait for all worker threads to finish
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    // Wait for baggage arrival thread to finish
    pthread_join(baggage_thread, NULL);

    // Clean up and destroy semaphore
    sem_destroy(&baggage_semaphore);

    printf("All bags processed successfully!\n");
    return 0;
}