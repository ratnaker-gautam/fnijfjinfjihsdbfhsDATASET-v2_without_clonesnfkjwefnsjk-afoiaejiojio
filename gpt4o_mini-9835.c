//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define MAX_BAGGAGE 10

typedef struct {
    int id;
    int baggage_count;
} BaggageHandler;

sem_t available_bags;
sem_t mutex;

void* baggage_handler(void* arg) {
    BaggageHandler* handler = (BaggageHandler*)arg;

    while (1) {
        // Wait to pick a bag
        sem_wait(&available_bags);
        sem_wait(&mutex);

        // Simulate baggage handling
        if (handler->baggage_count < MAX_BAGGAGE) {
            handler->baggage_count++;
            printf("Baggage Handler %d is handling a bag. Total bags: %d\n", handler->id, handler->baggage_count);
            sleep(rand() % 3); // Simulate handling time
        }

        sem_post(&mutex);
        sleep(1); // Waiting time before the next operation
    }
}

void* baggage_loader(void* arg) {
    while (1) {
        // Simulate loading baggage onto the system
        printf("Loading new baggage...\n");
        sem_post(&available_bags); // Notify a baggage handler that a bag is available
        sleep(rand() % 2 + 1);     // Random time to load new bags
    }
}

int main() {
    srand(time(NULL));

    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t loader_thread;

    sem_init(&available_bags, 0, 0); // Initialize the semaphore for available bags
    sem_init(&mutex, 0, 1); // Mutex for critical section

    // Create baggage handlers
    BaggageHandler handlers_data[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlers_data[i].id = i + 1;
        handlers_data[i].baggage_count = 0;
        pthread_create(&handlers[i], NULL, baggage_handler, &handlers_data[i]);
    }

    // Create baggage loader
    pthread_create(&loader_thread, NULL, baggage_loader, NULL);

    // Wait for the threads to finish (this won't happen in this simulation)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    pthread_join(loader_thread, NULL);

    // Cleanup semaphores (will never be reached)
    sem_destroy(&available_bags);
    sem_destroy(&mutex);

    return 0;
}