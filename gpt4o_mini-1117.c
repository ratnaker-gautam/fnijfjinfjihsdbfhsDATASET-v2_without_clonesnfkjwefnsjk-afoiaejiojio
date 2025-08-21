//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_BAGGAGE_HANDLERS 2

sem_t available_bags; // Semaphore representing available bags
sem_t bag_limit;      // Semaphore to limit bags at any time
int bags[MAX_BAGS];   // Array to hold bags
int count = 0;        // Count of current baggage

void* baggage_handler(void* arg) {
    int id = *(int*)arg;
    while (1) {
        sem_wait(&available_bags); // Wait for bag to be available
        sem_wait(&bag_limit);       // Ensure there's space to process bag
        
        // Simulating bag processing time
        printf("Baggage Handler %d started processing bag %d.\n", id, bags[count]);
        sleep(rand() % 3 + 1); // Random processing duration
        
        printf("Baggage Handler %d finished processing bag %d.\n", id, bags[count]);
        count++; // Move to the next bag
        
        sem_post(&bag_limit);      // Signal bag processing is done
        sleep(rand() % 3);         // Random pause before processing next bag
    }
}

void* conveyor_belt(void* arg) {
    while (1) {
        sem_wait(&bag_limit);       // Make sure we can add a new bag
        
        // Add a bag to the system
        int new_bag = rand() % 100; // Bag ID is random
        bags[count] = new_bag; // Add to bags
        printf("Conveyor Belt added bag %d.\n", new_bag);
        count++; // Increment bag count
        
        sem_post(&available_bags);   // Signal that a bag is ready for handling
        sleep(rand() % 2 + 1);       // Random interval to add bags
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t conveyors[NUM_CONVEYORS];
    
    sem_init(&available_bags, 0, 0); // Initial bag count is zero
    sem_init(&bag_limit, 0, MAX_BAGS); // Limit bags to MAX_BAGS
    
    int handler_ids[NUM_BAGGAGE_HANDLERS];
    
    // Create baggage handlers
    for(int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1; // Assign ID to handlers
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }
    
    // Create conveyor belts
    for(int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyors[i], NULL, conveyor_belt, NULL);
    }
    
    // Join threads (This will never happen in this infinite loop)
    for(int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    
    for(int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
    }
    
    sem_destroy(&available_bags);
    sem_destroy(&bag_limit);
    
    return 0;
}