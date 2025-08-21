//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Constants
#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_CHECKERS 2

// Semaphores
sem_t conveyor_sems[NUM_CONVEYORS];
sem_t checker_sems[NUM_CHECKERS];
sem_t bag_sem;

// Bag data structure
typedef struct bag {
    int id;
    int conveyor_id;
    int checker_id;
    int checked;
} bag_t;

// Bag queue
bag_t bag_queue[NUM_BAGS];

// Function to simulate a bag being placed on a conveyor
void *bag_loader(void *arg) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        // Create a bag
        bag_t bag;
        bag.id = i;
        bag.conveyor_id = rand() % NUM_CONVEYORS;
        bag.checker_id = -1;
        bag.checked = 0;

        // Place the bag on the queue
        sem_wait(&bag_sem);
        bag_queue[i] = bag;
        sem_post(&bag_sem);

        // Signal the conveyor that a bag is ready
        sem_post(&conveyor_sems[bag.conveyor_id]);
    }

    return NULL;
}

// Function to simulate a conveyor moving bags
void *conveyor(void *arg) {
    int id = (int)arg;

    while (1) {
        // Wait for a bag to be placed on the conveyor
        sem_wait(&conveyor_sems[id]);

        // Get the next bag from the queue
        bag_t bag;
        sem_wait(&bag_sem);
        int i;
        for (i = 0; i < NUM_BAGS; i++) {
            if (bag_queue[i].conveyor_id == id && !bag_queue[i].checked) {
                bag = bag_queue[i];
                bag_queue[i].checked = 1;
                break;
            }
        }
        sem_post(&bag_sem);

        // Move the bag to a checker
        sem_wait(&checker_sems[bag.checker_id]);
        bag.checker_id = bag.checker_id;
        sem_post(&checker_sems[bag.checker_id]);
    }

    return NULL;
}

// Function to simulate a checker checking bags
void *checker(void *arg) {
    int id = (int)arg;

    while (1) {
        // Wait for a bag to be moved to the checker
        sem_wait(&checker_sems[id]);

        // Get the next bag from the queue
        bag_t bag;
        sem_wait(&bag_sem);
        int i;
        for (i = 0; i < NUM_BAGS; i++) {
            if (bag_queue[i].checker_id == id && !bag_queue[i].checked) {
                bag = bag_queue[i];
                bag_queue[i].checked = 1;
                break;
            }
        }
        sem_post(&bag_sem);

        // Check the bag
        printf("Checker %d checking bag %d\n", id, bag.id);
        sleep(1);

        // Signal that the bag has been checked
        sem_post(&checker_sems[id]);
    }

    return NULL;
}

int main() {
    // Initialize semaphores
    int i;
    for (i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_sems[i], 0, 0);
    }
    for (i = 0; i < NUM_CHECKERS; i++) {
        sem_init(&checker_sems[i], 0, 0);
    }
    sem_init(&bag_sem, 0, 1);

    // Create threads
    pthread_t bag_loader_thread;
    pthread_t conveyor_threads[NUM_CONVEYORS];
    pthread_t checker_threads[NUM_CHECKERS];
    pthread_create(&bag_loader_thread, NULL, bag_loader, NULL);
    for (i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyor_threads[i], NULL, conveyor, (void *)i);
    }
    for (i = 0; i < NUM_CHECKERS; i++) {
        pthread_create(&checker_threads[i], NULL, checker, (void *)i);
    }

    // Join threads
    pthread_join(bag_loader_thread, NULL);
    for (i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyor_threads[i], NULL);
    }
    for (i = 0; i < NUM_CHECKERS; i++) {
        pthread_join(checker_threads[i], NULL);
    }

    // Destroy semaphores
    for (i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_sems[i]);
    }
    for (i = 0; i < NUM_CHECKERS; i++) {
        sem_destroy(&checker_sems[i]);
    }
    sem_destroy(&bag_sem);

    return 0;
}