//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_HANDLERS 5

sem_t emptySlots; 
sem_t fullSlots; 
pthread_mutex_t mutex;

struct Bag {
    int id;
    char *status;
};

struct Bag conveyorBelt[MAX_BAGS];
int head = 0, tail = 0;

void* baggageProducer(void* param) {
    for (int i = 0; i < 20; i++) {
        sem_wait(&emptySlots);
        pthread_mutex_lock(&mutex);

        conveyorBelt[tail].id = i + 1;
        conveyorBelt[tail].status = "Arrived";
        printf("Bag %d has been added to the conveyor.\n", conveyorBelt[tail].id);
        tail = (tail + 1) % MAX_BAGS;

        pthread_mutex_unlock(&mutex);
        sem_post(&fullSlots);
        sleep(rand() % 3);
    }
    return NULL;
}

void* baggageHandler(void* param) {
    while (1) {
        sem_wait(&fullSlots);
        pthread_mutex_lock(&mutex);

        int bagId = conveyorBelt[head].id;
        printf("Handler %ld is processing Bag %d...\n", (long)param, bagId);

        conveyorBelt[head].status = "Processed";
        head = (head + 1) % MAX_BAGS;
        printf("Bag %d has been processed.\n", bagId);

        pthread_mutex_unlock(&mutex);
        sem_post(&emptySlots);
        sleep(rand() % 5);
    }
    return NULL;
}

int main() {
    pthread_t producers[1];
    pthread_t handlers[NUM_HANDLERS];

    srand(time(NULL));

    sem_init(&emptySlots, 0, MAX_BAGS);
    sem_init(&fullSlots, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&producers[0], NULL, baggageProducer, NULL);
    
    for (long i = 0; i < NUM_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggageHandler, (void*)i);
    }

    pthread_join(producers[0], NULL);

    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_cancel(handlers[i]); // Gracefully terminate handlers
    }
    
    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mutex);

    printf("Baggage handling simulation complete.\n");
    
    return 0;
}