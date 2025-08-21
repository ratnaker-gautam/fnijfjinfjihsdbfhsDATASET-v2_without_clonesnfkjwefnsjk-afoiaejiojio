//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function
#include <pthread.h> // for multithreading

#define MAX_BAGS 10

typedef struct {
    int id;
    char destination[50];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} ConveyorBelt;

ConveyorBelt conveyorBelt;

void* produce_bags(void* arg) {
    const char* destinations[] = {
        "Paris",
        "Tokyo",
        "New York",
        "London",
        "Berlin",
        "Sydney"
    };
    
    for (int i = 0; i < 20; i++) {
        pthread_mutex_lock(&conveyorBelt.mutex);
        
        while (conveyorBelt.count == MAX_BAGS) {
            printf("Conveyor belt is full! Producing thread is waiting...\n");
            pthread_cond_wait(&conveyorBelt.cond, &conveyorBelt.mutex);
        }
        
        Bag newBag;
        newBag.id = i + 1;
        snprintf(newBag.destination, sizeof(newBag.destination), "%s", destinations[i % 6]);
        
        conveyorBelt.bags[conveyorBelt.count] = newBag;
        conveyorBelt.count++;
        
        printf("Produced bag ID: %d, Destination: %s\n", newBag.id, newBag.destination);
        
        pthread_cond_signal(&conveyorBelt.cond);
        pthread_mutex_unlock(&conveyorBelt.mutex);
        
        sleep(1); // simulate time taken to produce a bag
    }
    return NULL;
}

void* process_bags(void* arg) {
    while (1) {
        pthread_mutex_lock(&conveyorBelt.mutex);
        
        while (conveyorBelt.count == 0) {
            printf("No bags to process! Processing thread is waiting...\n");
            pthread_cond_wait(&conveyorBelt.cond, &conveyorBelt.mutex);
        }
        
        Bag bagToProcess = conveyorBelt.bags[conveyorBelt.count - 1];
        conveyorBelt.count--;
        
        printf("Processed bag ID: %d, Destination: %s\n", bagToProcess.id, bagToProcess.destination);
        
        pthread_cond_signal(&conveyorBelt.cond);
        pthread_mutex_unlock(&conveyorBelt.mutex);
        
        sleep(2); // simulate time taken to process a bag
    }
    return NULL;
}

int main() {
    pthread_t producer, processor;

    conveyorBelt.count = 0;
    pthread_mutex_init(&conveyorBelt.mutex, NULL);
    pthread_cond_init(&conveyorBelt.cond, NULL);

    pthread_create(&producer, NULL, produce_bags, NULL);
    pthread_create(&processor, NULL, process_bags, NULL);

    pthread_join(producer, NULL);
    pthread_cancel(processor); // End the processor thread after all bags produced
    pthread_join(processor, NULL);

    pthread_mutex_destroy(&conveyorBelt.mutex);
    pthread_cond_destroy(&conveyorBelt.cond);

    printf("Baggage handling simulation has ended peacefully. Thank you!\n");
    return 0;
}