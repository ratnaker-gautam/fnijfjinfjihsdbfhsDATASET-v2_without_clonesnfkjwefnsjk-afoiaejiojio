//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3
#define NUM_LOADER_THREADS 2

sem_t available_baggage;
sem_t conveyor_belts[NUM_CONVEYORS];

typedef struct {
    int id;
} Baggage;

void* baggage_loader(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        Baggage* bag = malloc(sizeof(Baggage));
        bag->id = i + 1;
        
        // Simulate baggage loading delay
        usleep(rand() % 500000);
        printf("Loader: Loading baggage %d\n", bag->id);
        
        // Wait for available baggage space
        sem_wait(&available_baggage);
        
        // Simulate placing the baggage onto one of the conveyors
        int conveyor_id = rand() % NUM_CONVEYORS;
        sem_wait(&conveyor_belts[conveyor_id]);
        
        printf("Loader: Baggage %d placed on conveyor %d\n", bag->id, conveyor_id + 1);
        sem_post(&conveyor_belts[conveyor_id]);
        free(bag);
    }
    return NULL;
}

void* baggage_processor(void* arg) {
    while (1) {
        // Simulate processing of baggage
        for (int i = 0; i < NUM_CONVEYORS; i++) {
            if (sem_trywait(&conveyor_belts[i]) == 0) {
                // Simulate baggage processing delay
                usleep(rand() % 1000000);
                printf("Processor: Processed baggage from conveyor %d\n", i + 1);
                sem_post(&conveyor_belts[i]);
            }
        }
        usleep(100000); // Sleep briefly to reduce CPU usage
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize semaphores
    sem_init(&available_baggage, 0, 1);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_belts[i], 0, 1);
    }
    
    // Create loaders and processors
    pthread_t loaders[NUM_LOADER_THREADS];
    pthread_t processor_thread;

    // Start baggage processor
    pthread_create(&processor_thread, NULL, baggage_processor, NULL);

    // Start baggage loaders
    for (int i = 0; i < NUM_LOADER_THREADS; i++) {
        pthread_create(&loaders[i], NULL, baggage_loader, NULL);
    }

    // Join loader threads
    for (int i = 0; i < NUM_LOADER_THREADS; i++) {
        pthread_join(loaders[i], NULL);
    }

    // Signal to stop the processor thread (not implemented in this simplistic version).
    pthread_cancel(processor_thread);
    pthread_join(processor_thread, NULL);
    
    // Cleanup semaphores
    sem_destroy(&available_baggage);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_belts[i]);
    }

    printf("Simulation complete.\n");
    return 0;
}