//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_HANDLERS 2
#define BAGGAGE_TIME 2 // Time taken for a single baggage operation (in seconds)

typedef struct {
    int id;
    int weight;
} baggage_t;

typedef struct {
    baggage_t bags[MAX_BAGS];
    int front;
    int rear;
} conveyor_belt_t;

conveyor_belt_t conveyor_belt[NUM_CONVEYORS];
sem_t empty, full[NUM_CONVEYORS];
pthread_mutex_t mutex[NUM_CONVEYORS];

void initialize_conveyor_belts() {
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_belt[i].front = 0;
        conveyor_belt[i].rear = 0;
        sem_init(&empty, 0, MAX_BAGS);
        sem_init(&full[i], 0, 0);
        pthread_mutex_init(&mutex[i], NULL);
    }
}

void add_baggage(int conveyor_id, baggage_t bag) {
    sem_wait(&empty); // Wait for an empty space
    pthread_mutex_lock(&mutex[conveyor_id]);
    
    conveyor_belt[conveyor_id].bags[conveyor_belt[conveyor_id].rear] = bag;
    conveyor_belt[conveyor_id].rear = (conveyor_belt[conveyor_id].rear + 1) % MAX_BAGS;
    
    pthread_mutex_unlock(&mutex[conveyor_id]);
    sem_post(&full[conveyor_id]); // Signal that a new bag is available
}

baggage_t remove_baggage(int conveyor_id) {
    sem_wait(&full[conveyor_id]); // Wait for a bag to be present
    pthread_mutex_lock(&mutex[conveyor_id]);
    
    baggage_t bag = conveyor_belt[conveyor_id].bags[conveyor_belt[conveyor_id].front];
    conveyor_belt[conveyor_id].front = (conveyor_belt[conveyor_id].front + 1) % MAX_BAGS;
    
    pthread_mutex_unlock(&mutex[conveyor_id]);
    sem_post(&empty); // Signal that a space is now empty
    return bag;
}

void* baggage_producer(void* param) {
    int conveyor_id = *((int*)param);
    for (int i = 0; i < 5; i++) {
        baggage_t bag = { .id = i + 1, .weight = rand() % 50 + 1 };
        add_baggage(conveyor_id, bag);
        printf("Producer produced: Baggage ID %d with weight %d on Conveyor %d\n", bag.id, bag.weight, conveyor_id);
        sleep(BAGGAGE_TIME);
    }
    return NULL;
}

void* baggage_consumer(void* param) {
    int handler_id = *((int*)param);
    for (int i = 0; i < 5; i++) {
        for (int conveyor_id = 0; conveyor_id < NUM_CONVEYORS; conveyor_id++) {
            baggage_t bag = remove_baggage(conveyor_id);
            printf("Handler %d processed: Baggage ID %d with weight %d from Conveyor %d\n", handler_id, bag.id, bag.weight, conveyor_id);
            sleep(BAGGAGE_TIME);
        }
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_CONVEYORS], consumers[NUM_HANDLERS];
    int conveyor_ids[NUM_CONVEYORS];
    int handler_ids[NUM_HANDLERS];

    srand(time(NULL));
    initialize_conveyor_belts();

    // Create producer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_ids[i] = i;
        pthread_create(&producers[i], NULL, baggage_producer, &conveyor_ids[i]);
    }

    // Create consumer threads
    for (int i = 0; i < NUM_HANDLERS; i++) {
        handler_ids[i] = i + 1; // Handlers are 1-indexed
        pthread_create(&consumers[i], NULL, baggage_consumer, &handler_ids[i]);
    }

    // Join all producer threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Join all consumer threads
    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Destroy semaphores and mutexes
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&full[i]);
        pthread_mutex_destroy(&mutex[i]);
    }
    
    printf("Baggage handling simulation completed.\n");
    return 0;
}