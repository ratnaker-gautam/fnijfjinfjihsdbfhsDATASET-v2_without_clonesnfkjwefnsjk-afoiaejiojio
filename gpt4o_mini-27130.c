//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGGAGE 5
#define NUM_TERMINALS 3
#define NUM_BAGGAGE_HANDLERS 2

typedef struct {
    int id;
    int baggage_count;
} Terminal;

Terminal terminals[NUM_TERMINALS];
sem_t baggage_semaphore;

void* baggage_handler(void* arg) {
    while (1) {
        // Wait for semaphore signal
        sem_wait(&baggage_semaphore);

        for (int i = 0; i < NUM_TERMINALS; i++) {
            if (terminals[i].baggage_count > 0) {
                printf("Handler: Processing baggage from Terminal %d\n", terminals[i].id);
                terminals[i].baggage_count--;
                sleep(1); // Simulate baggage processing time
                printf("Handler: Baggage from Terminal %d processed. Remaining: %d\n",
                        terminals[i].id, terminals[i].baggage_count);
            }
        }
        
        // Signal to release the baggage handler
        sem_post(&baggage_semaphore);
        sleep(1); // To prevent busy waiting
    }
    return NULL;
}

void* terminal(void* arg) {
    Terminal* terminal = (Terminal*) arg;
    while (1) {
        // Simulate baggage creation at random intervals
        sleep(rand() % 5 + 1);
        
        // Check if there's capacity for new baggage
        if (terminal->baggage_count < MAX_BAGGAGE) {
            terminal->baggage_count++;
            printf("Terminal %d: New baggage added. Total: %d\n",
                    terminal->id, terminal->baggage_count);
            sem_post(&baggage_semaphore); // Signal baggage handler that new baggage is available
        } else {
            printf("Terminal %d: Baggage limit reached. Current: %d\n",
                    terminal->id, terminal->baggage_count);
        }
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t terminals_threads[NUM_TERMINALS];
    sem_init(&baggage_semaphore, 0, 1);
    
    // Initialize terminals
    for (int i = 0; i < NUM_TERMINALS; i++) {
        terminals[i].id = i + 1;
        terminals[i].baggage_count = 0;
    }
    
    // Create baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        if (pthread_create(&handlers[i], NULL, baggage_handler, NULL) != 0) {
            fprintf(stderr, "Error creating baggage handler thread\n");
            return 1;
        }
    }

    // Create terminal threads
    for (int i = 0; i < NUM_TERMINALS; i++) {
        if (pthread_create(&terminals_threads[i], NULL, terminal, &terminals[i]) != 0) {
            fprintf(stderr, "Error creating terminal thread\n");
            return 1;
        }
    }

    // Wait for terminal threads to finish (in this case they won't)
    for (int i = 0; i < NUM_TERMINALS; i++) {
        pthread_join(terminals_threads[i], NULL);
    }

    // Cleanup
    sem_destroy(&baggage_semaphore);
    return 0;
}