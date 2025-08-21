//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_BAGGAGE_HANDLERS 2

sem_t conveyor_belts[NUM_CONVEYORS];
sem_t baggage_queue;
int bags_in_conveyor[NUM_CONVEYORS] = {0};
int total_bags = 0;

void* baggage_production(void* arg) {
    int bag_id = 0;
    while (1) {
        sleep(rand() % 3 + 1);  // Simulate time taken to produce a bag
        bag_id++;
        printf("Producing Bag %d\n", bag_id);
        
        sem_wait(&baggage_queue); // Wait until there is room in the queue

        int assigned_conveyor = -1;
        for (int i = 0; i < NUM_CONVEYORS; i++) {
            if (bags_in_conveyor[i] < MAX_BAGS) {
                assigned_conveyor = i;
                bags_in_conveyor[i]++;
                printf("Bag %d assigned to Conveyor %d\n", bag_id, assigned_conveyor);
                total_bags++;
                break;
            }
        }

        if (assigned_conveyor == -1) {
            printf("All conveyors full! Bag %d is waiting...\n", bag_id);
        }

        sem_post(&baggage_queue); // Release the access to the baggage queue
    }
    return NULL;
}

void* baggage_handling(void* arg) {
    while (1) {
        sleep(rand() % 3 + 1); // Simulate time taken to handle a bag

        sem_wait(&baggage_queue); // Access to the baggage queue

        int handled = 0;
        for (int i = 0; i < NUM_CONVEYORS; i++) {
            if (bags_in_conveyor[i] > 0) {
                bags_in_conveyor[i]--;
                handled = 1;
                printf("Handling bag from Conveyor %d. Remaining Bags: %d\n", i, bags_in_conveyor[i]);
                break;
            }
        }
        
        if (handled == 0) {
            printf("No bags to handle at the moment.\n");
        }

        sem_post(&baggage_queue); // Release access to the baggage queue
    }
    return NULL;
}

int main() {
    pthread_t producers[1], handlers[NUM_BAGGAGE_HANDLERS];
    
    // Initialize semaphores
    sem_init(&baggage_queue, 0, 1);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_belts[i], 0, 1);
    }

    // Create baggage producer thread
    if (pthread_create(&producers[0], NULL, baggage_production, NULL) != 0) {
        fprintf(stderr, "Error creating producer thread\n");
        return 1;
    }

    // Create baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        if (pthread_create(&handlers[i], NULL, baggage_handling, NULL) != 0) {
            fprintf(stderr, "Error creating handler thread\n");
            return 1;
        }
    }

    // Allow the threads to run for a limited time
    sleep(30); // Simulate running duration

    // Cleanup: Join threads (this would normally be done to clean up worker threads)
    pthread_cancel(producers[0]);
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
    }

    // Destroy semaphores
    sem_destroy(&baggage_queue);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_belts[i]);
    }

    printf("Simulation ended. Total bags produced: %d\n", total_bags);
    
    return 0;
}