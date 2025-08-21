//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define NUM_BAGGAGE_HANDLERS 3
#define NUM_FLIGHTS 5

typedef struct {
    int id;
    int baggage_count;
} Flight;

Flight flights[NUM_FLIGHTS];
sem_t baggage_sems[NUM_BAGGAGE_HANDLERS];
pthread_mutex_t mutex;

void* baggage_handler(void* arg) {
    int handler_id = *(int*)arg;

    while (1) {
        for (int i = 0; i < NUM_FLIGHTS; i++) {
            // Try to take bags from the flight if available
            if (flights[i].baggage_count > 0) {
                sem_wait(&baggage_sems[handler_id]);

                pthread_mutex_lock(&mutex);
                if (flights[i].baggage_count > 0) {
                    flights[i].baggage_count--;
                    printf("Handler %d processed baggage for Flight %d. Remaining bags: %d\n", 
                           handler_id, flights[i].id, flights[i].baggage_count);
                }
                pthread_mutex_unlock(&mutex);

                sem_post(&baggage_sems[handler_id]);

                usleep(rand() % 100000); // Simulate time taken to handle baggage
            }
        }
        usleep(100000); // Handler waits before trying again
    }
    return NULL;
}

void* flight(void* arg) {
    Flight* flight = (Flight*)arg;
    int bags_to_add = rand() % (MAX_BAGGAGE + 1);

    pthread_mutex_lock(&mutex);
    flight->baggage_count += bags_to_add;
    printf("Flight %d added %d bags. Total bags now: %d\n", flight->id, bags_to_add, flight->baggage_count);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t flights_threads[NUM_FLIGHTS];
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    pthread_mutex_init(&mutex, NULL);
    
    // Initialize the baggage semaphores
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_init(&baggage_sems[i], 0, 1);
        handler_ids[i] = i;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    // Initialize and create flight threads
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].id = i + 1;
        flights[i].baggage_count = 0;
        pthread_create(&flights_threads[i], NULL, flight, (void*)&flights[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_join(flights_threads[i], NULL);
    }

    // This is just to let the handlers keep processing (for demo purpose)
    // In real usage, you might want to have a proper shutdown mechanism.
    sleep(10); // Let baggage handlers work for 10 seconds

    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]); // Cancel handlers after demo
        pthread_join(handlers[i], NULL);
    }

    // Clean up resources
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_destroy(&baggage_sems[i]);
    }
    pthread_mutex_destroy(&mutex);

    printf("Baggage handling simulation complete.\n");
    return 0;
}