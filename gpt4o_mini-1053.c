//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 5
#define NUM_BAGGAGE_HANDLERS 3

sem_t baggage_semaphore;
pthread_mutex_t lock;
int total_bags_processed = 0;

typedef struct {
    int bag_id;
    int handler_id;
} Baggage;

void* baggage_handler(void* arg) {
    int handler_id = *(int*)arg;

    while (1) {
        sem_wait(&baggage_semaphore);
        
        pthread_mutex_lock(&lock);
        if (total_bags_processed >= MAX_BAGS) {
            pthread_mutex_unlock(&lock);
            sem_post(&baggage_semaphore);
            break;
        }

        int bag_id = total_bags_processed;
        total_bags_processed++;
        pthread_mutex_unlock(&lock);

        printf("Handler %d processing bag %d...\n", handler_id, bag_id);
        sleep(rand() % 3 + 1); // Simulate time taken to process the bag
        printf("Handler %d completed bag %d.\n", handler_id, bag_id);

        sem_post(&baggage_semaphore);
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    sem_init(&baggage_semaphore, 0, MAX_BAGS);
    pthread_mutex_init(&lock, NULL);

    printf("Starting baggage handling simulation...\n");

    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    // Wait for all handlers to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    sem_destroy(&baggage_semaphore);

    printf("All bags processed.\n");
    
    return 0;
}