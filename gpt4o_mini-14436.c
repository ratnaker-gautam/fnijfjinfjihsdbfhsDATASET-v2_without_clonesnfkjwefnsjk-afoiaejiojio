//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BAGS 10
#define CONVEYOR_BELT_CAPACITY 5
#define NUM_CHECK_IN 3

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

int conveyor_belt[CONVEYOR_BELT_CAPACITY];
int in = 0, out = 0;

void* check_in(void* arg) {
    int bag_id;
    for (bag_id = 0; bag_id < BAGS; bag_id++) {
        sleep(rand() % 3); // Simulate time taken to check in a bag
        sem_wait(&empty);   // Wait for an empty space on the conveyor belt
        pthread_mutex_lock(&mutex);

        conveyor_belt[in] = bag_id;
        printf("Check-in: Bag %d added to the conveyor belt.\n", bag_id);
        in = (in + 1) % CONVEYOR_BELT_CAPACITY;

        pthread_mutex_unlock(&mutex);
        sem_post(&full);    // Signal that a new bag is available
    }
    return NULL;
}

void* baggage_handler(void* arg) {
    int bag_id;
    while (1) {
        sem_wait(&full);  // Wait for a bag to be available
        pthread_mutex_lock(&mutex);

        bag_id = conveyor_belt[out];
        printf("Handler: Bag %d picked up from the conveyor belt.\n", bag_id);
        out = (out + 1) % CONVEYOR_BELT_CAPACITY;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);  // Signal that space is available

        sleep(rand() % 2); // Simulate handling time
        printf("Handler: Bag %d processed and sent to loading area.\n", bag_id);
    }
    return NULL;
}

int main() {
    pthread_t check_in_threads[NUM_CHECK_IN];
    pthread_t baggage_handler_thread;

    sem_init(&empty, 0, CONVEYOR_BELT_CAPACITY); // Empty slots in conveyor belt
    sem_init(&full, 0, 0); // No bags initially
    pthread_mutex_init(&mutex, NULL);

    // Create baggage handler thread
    pthread_create(&baggage_handler_thread, NULL, baggage_handler, NULL);
    
    // Create check-in threads
    for (int i = 0; i < NUM_CHECK_IN; i++) {
        pthread_create(&check_in_threads[i], NULL, check_in, NULL);
    }

    // Wait for all check-in threads to finish
    for (int i = 0; i < NUM_CHECK_IN; i++) {
        pthread_join(check_in_threads[i], NULL);
    }

    // Stop the baggage handler after check-in is complete
    pthread_cancel(baggage_handler_thread);

    // Cleanup
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("All bags processed. Airport Baggage Handling Simulation finished.\n");
    return 0;
}