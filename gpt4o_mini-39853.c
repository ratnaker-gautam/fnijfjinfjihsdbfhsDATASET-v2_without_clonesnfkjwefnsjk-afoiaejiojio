//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 20 // Maximum number of bags
#define NUM_CONVEYORS 3 // Number of conveyor belts
#define BAG_WEIGHT_LIMIT 30 // Max weight of a bag for normal handling

typedef struct {
    int id;
    int weight;
} Bag;

Bag bags[MAX_BAGS];
int bag_count = 0;
sem_t bag_sem; // Semaphore for bag count control
pthread_mutex_t bag_mutex; // Mutex for bag access

void* conveyor_belt(void* arg);
void* bag_handler(void* arg);

int main() {
    srand(time(NULL));
    pthread_t conveyors[NUM_CONVEYORS];
    pthread_t handlers[NUM_CONVEYORS];
    
    sem_init(&bag_sem, 0, MAX_BAGS);
    pthread_mutex_init(&bag_mutex, NULL);

    // Create conveyor belts
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyors[i], NULL, conveyor_belt, (void*)&i);
        pthread_create(&handlers[i], NULL, bag_handler, (void*)&i);
    }

    // Join all threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    sem_destroy(&bag_sem);
    pthread_mutex_destroy(&bag_mutex);

    return 0;
}

void* conveyor_belt(void* arg) {
    int conveyor_id = *(int*)arg;

    while (1) {
        sleep(rand() % 3 + 1); // Wait for a random time
        int weight = rand() % 50 + 1; // Generate random bag weight
        int bag_id;

        sem_wait(&bag_sem); // Wait if bags are full

        pthread_mutex_lock(&bag_mutex);
        if (bag_count < MAX_BAGS) {
            bag_id = bag_count;
            bags[bag_count].id = bag_id;
            bags[bag_count].weight = weight;
            bag_count++;
            printf("Conveyor %d: Bag %d with weight %d kg loaded.\n", conveyor_id, bag_id, weight);
        }
        pthread_mutex_unlock(&bag_mutex);
    }
    return NULL;
}

void* bag_handler(void* arg) {
    int handler_id = *(int*)arg;

    while (1) {
        sleep(rand() % 2 + 1); // Wait for a random time
        
        pthread_mutex_lock(&bag_mutex);
        if (bag_count > 0) {
            Bag bag = bags[--bag_count]; // Take the last bag
            printf("Handler %d: Bag %d with weight %d kg processed.\n", handler_id, bag.id, bag.weight);
        }
        pthread_mutex_unlock(&bag_mutex);

        sem_post(&bag_sem); // Increase available bag slots
    }
    return NULL;
}