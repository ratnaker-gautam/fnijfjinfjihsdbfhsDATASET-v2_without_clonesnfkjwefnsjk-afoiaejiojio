//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 5
#define TOTAL_BAGS 20

typedef struct {
    int id;
} Bag;

Bag baggage[MAX_BAGS];
sem_t available_bags;
sem_t baggage_lock;

void* check_in(void* arg) {
    int id = *(int*) arg;
    for (int i = 0; i < TOTAL_BAGS; i++) {
        sem_wait(&available_bags); // Wait for available space in baggage
        sem_wait(&baggage_lock);   // Lock the baggage management

        // Add bag
        baggage[i % MAX_BAGS] = (Bag){.id = i + 1};
        printf("Check-in counter %d: Checked in bag %d\n", id, i + 1);

        sem_post(&baggage_lock);   // Release the baggage management
        sleep(rand() % 3);         // Simulate check-in time
    }
    pthread_exit(NULL);
}

void* load_bags(void* arg) {
    for (int i = 0; i < TOTAL_BAGS; i++) {
        sem_wait(&baggage_lock);   // Lock the baggage management
        
        // Simulate loading bags
        printf("Loading bag %d\n", baggage[i % MAX_BAGS].id);
        
        sem_post(&baggage_lock);    // Release the baggage management
        sem_post(&available_bags);   // Open the spot for next bag
        sleep(rand() % 2);         // Simulate loading time
    }
    pthread_exit(NULL);
}

void* unload_bags(void* arg) {
    for (int i = 0; i < TOTAL_BAGS; i++) {
        sem_wait(&available_bags); // Wait for a bag to be unloaded
        sem_wait(&baggage_lock);   // Lock the baggage management

        // Simulate unloading bags
        printf("Unloading bag %d\n", baggage[i % MAX_BAGS].id);
        
        sem_post(&baggage_lock);   // Release the baggage management
        sleep(rand() % 3);         // Simulate unloading time
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t checkin_threads[3];
    pthread_t load_thread, unload_thread;
    sem_init(&available_bags, 0, MAX_BAGS); // Initialize semaphore for available baggage spots
    sem_init(&baggage_lock, 0, 1);          // Binary semaphore for baggage management

    // Create check-in threads
    int counter_ids[3] = {1, 2, 3};
    for (int i = 0; i < 3; i++) {
        pthread_create(&checkin_threads[i], NULL, check_in, &counter_ids[i]);
    }

    // Create load and unload threads
    pthread_create(&load_thread, NULL, load_bags, NULL);
    pthread_create(&unload_thread, NULL, unload_bags, NULL);

    // Wait for check-in threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(checkin_threads[i], NULL);
    }

    // Wait for load and unload threads to finish
    pthread_join(load_thread, NULL);
    pthread_join(unload_thread, NULL);

    // Clean up semaphores
    sem_destroy(&available_bags);
    sem_destroy(&baggage_lock);

    printf("Baggage handling simulation completed successfully.\n");
    return 0;
}