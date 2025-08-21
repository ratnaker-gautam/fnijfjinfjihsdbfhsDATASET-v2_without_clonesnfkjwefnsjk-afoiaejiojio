//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 100
#define MAX_HANDLERS 5

typedef struct {
    int id;
    char status[20];  // e.g., "Waiting", "Processed", "Loaded"
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int baggageCount = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* handle_baggage(void* handler_id) {
    int id = *(int*) handler_id;
    while (1) {
        pthread_mutex_lock(&mutex);
        if (baggageCount > 0) {
            Baggage* bag = &baggageQueue[--baggageCount];
            pthread_mutex_unlock(&mutex);
            
            printf("Handler %d processing baggage %d\n", id, bag->id);
            strcpy(bag->status, "Processed");
            sleep(rand() % 3 + 1);  // Simulate time taken to process
            printf("Handler %d finished baggage %d\n", id, bag->id);
            bag->id = (rand() % 1000);  // Assign a random flight number for loading
            strcpy(bag->status, "Loaded");
            
            // Simulating loading process
            printf("Baggage %d is now loaded onto flight %d\n", bag->id, bag->id);
        } else {
            pthread_mutex_unlock(&mutex);
            sleep(1);  // No baggage to process
        }
    }
}

void add_baggage(int baggage_id) {
    pthread_mutex_lock(&mutex);
    if (baggageCount < MAX_BAGGAGE) {
        baggageQueue[baggageCount].id = baggage_id;
        strcpy(baggageQueue[baggageCount].status, "Waiting");
        baggageCount++;
        printf("Baggage %d added to the queue.\n", baggage_id);
    } else {
        printf("Baggage queue is full! Cannot add baggage %d.\n", baggage_id);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));
    pthread_t handlers[MAX_HANDLERS];
    int handler_ids[MAX_HANDLERS];

    for (int i = 0; i < MAX_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, handle_baggage, &handler_ids[i]);
    }

    for (int i = 0; i < 20; i++) {
        add_baggage(i + 1);
        sleep(rand() % 2 + 1);  // Simulate time between baggage arrivals
    }

    // Simulate a short run before shutting down
    sleep(10);
    
    printf("Shutting down the simulation...\n");

    for (int i = 0; i < MAX_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
        pthread_join(handlers[i], NULL);
    }

    printf("All handlers have been shut down.\n");

    return 0;
}