//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3
#define MAX_CAPACITY 5

typedef struct {
    int id;
    int weight;
} Baggage;

typedef struct {
    Baggage *baggages[MAX_CAPACITY];
    int front, rear, count;
    sem_t full, empty;
    pthread_mutex_t lock;
} Conveyor;

Conveyor conveyers[NUM_CONVEYORS];

void init_conveyor(Conveyor *conveyor) {
    conveyor->front = conveyor->rear = conveyor->count = 0;
    sem_init(&conveyor->full, 0, 0);
    sem_init(&conveyor->empty, 0, MAX_CAPACITY);
    pthread_mutex_init(&conveyor->lock, NULL);
}

void *baggage_handler(void *arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        Baggage *baggage = (Baggage *)malloc(sizeof(Baggage));
        baggage->id = i + 1;
        baggage->weight = rand() % 20 + 1; // Random weight between 1 and 20kg
        
        int conveyor_index = rand() % NUM_CONVEYORS;

        sem_wait(&conveyers[conveyor_index].empty);
        pthread_mutex_lock(&conveyers[conveyor_index].lock);

        conveyers[conveyor_index].baggages[conveyers[conveyor_index].rear] = baggage;
        conveyers[conveyor_index].rear = (conveyers[conveyor_index].rear + 1) % MAX_CAPACITY;
        conveyers[conveyor_index].count++;

        printf("Baggage %d (Weight: %dkg) loaded onto Conveyor %d\n", baggage->id, baggage->weight, conveyor_index + 1);

        pthread_mutex_unlock(&conveyers[conveyor_index].lock);
        sem_post(&conveyers[conveyor_index].full);

        sleep(rand() % 3); // Simulate the time taken to create next baggage
    }
    return NULL;
}

void *conveyor_handler(void *arg) {
    int conveyor_index = *(int *)arg;
    while (1) {
        sem_wait(&conveyers[conveyor_index].full);
        pthread_mutex_lock(&conveyers[conveyor_index].lock);
        
        Baggage *baggage = conveyers[conveyor_index].baggages[conveyers[conveyor_index].front];
        conveyers[conveyor_index].front = (conveyers[conveyor_index].front + 1) % MAX_CAPACITY;
        conveyers[conveyor_index].count--;

        printf("Conveyor %d processed Baggage %d (Weight: %dkg)\n", conveyor_index + 1, baggage->id, baggage->weight);
        
        free(baggage); // Free the memory allocated for baggage

        pthread_mutex_unlock(&conveyers[conveyor_index].lock);
        sem_post(&conveyers[conveyor_index].empty);
        
        sleep(rand() % 3); // Simulate the time taken to process the baggage
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        init_conveyor(&conveyers[i]);
    }

    pthread_t baggageThread;
    pthread_t conveyorThreads[NUM_CONVEYORS];

    pthread_create(&baggageThread, NULL, baggage_handler, NULL);
    
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        int *arg = malloc(sizeof(*arg));
        *arg = i;
        pthread_create(&conveyorThreads[i], NULL, conveyor_handler, arg);
    }

    pthread_join(baggageThread, NULL);
    
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_cancel(conveyorThreads[i]);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyers[i].full);
        sem_destroy(&conveyers[i].empty);
        pthread_mutex_destroy(&conveyers[i].lock);
    }

    return 0;
}