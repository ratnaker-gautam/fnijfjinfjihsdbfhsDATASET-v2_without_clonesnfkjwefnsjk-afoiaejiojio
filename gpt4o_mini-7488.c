//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BAGGAGE_CAPACITY 5
#define NUM_BAGGAGE 20

sem_t baggage_semaphore;
pthread_mutex_t baggage_mutex;
int baggage_count = 0;

typedef struct {
    int id;
} Baggage;

Baggage baggage_queue[NUM_BAGGAGE];

void* baggage_handler(void* arg) {
    while (1) {
        sem_wait(&baggage_semaphore);

        pthread_mutex_lock(&baggage_mutex);
        if (baggage_count > 0) {
            Baggage bag = baggage_queue[baggage_count - 1];
            baggage_count--;
            printf("Handler %ld picked up baggage %d\n", pthread_self(), bag.id);
        }
        pthread_mutex_unlock(&baggage_mutex);

        sleep(rand() % 2 + 1); // Simulate the time taken to handle baggage

        if (baggage_count <= 0) break; // Quit if no more baggage
    }
    return NULL;
}

void* baggage_producer(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_mutex_lock(&baggage_mutex);
        if (baggage_count < BAGGAGE_CAPACITY) {
            baggage_queue[baggage_count].id = i + 1;
            baggage_count++;
            printf("Producer added baggage %d\n", i + 1);
            sem_post(&baggage_semaphore);
        } else {
            printf("Baggage handler full, waiting...\n");
        }
        pthread_mutex_unlock(&baggage_mutex);
        sleep(rand() % 3); // Simulate variable time between baggage arrivals
    }
    return NULL;
}

int main() {
    pthread_t producer_thread;
    pthread_t handler_threads[3];
    
    sem_init(&baggage_semaphore, 0, 0);
    pthread_mutex_init(&baggage_mutex, NULL);

    srand(time(NULL));

    // Create the baggage producer thread
    pthread_create(&producer_thread, NULL, baggage_producer, NULL);

    // Create baggage handler threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&handler_threads[i], NULL, baggage_handler, NULL);
    }

    // Wait for the producer to finish
    pthread_join(producer_thread, NULL);

    // Ensuring all baggage is handled before exiting
    while (baggage_count > 0) {
        sleep(1); // Wait for handlers to process remaining baggage
    }
    
    // Wait for all handler threads to finish
    for (int i = 0; i < 3; i++) {
        sem_post(&baggage_semaphore); // Allow handlers to terminate
    }
    for (int i = 0; i < 3; i++) {
        pthread_join(handler_threads[i], NULL);
    }

    sem_destroy(&baggage_semaphore);
    pthread_mutex_destroy(&baggage_mutex);

    printf("All baggage processed successfully!\n");
    return 0;
}