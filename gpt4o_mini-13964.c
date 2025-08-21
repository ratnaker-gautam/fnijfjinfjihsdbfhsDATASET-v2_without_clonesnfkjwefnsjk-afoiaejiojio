//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

// Structure to represent baggage
typedef struct {
    int id;
    int weight;
    int state; // 0: waiting, 1: processing, 2: delivered
} Bag;

// Conveyor belt
Bag conveyor_belts[NUM_CONVEYORS][MAX_BAGS];
int belt_count[NUM_CONVEYORS] = {0, 0, 0};

// Semaphores
sem_t empty[NUM_CONVEYORS], full[NUM_CONVEYORS], mutex[NUM_CONVEYORS];

// Function prototypes
void* baggage_producer(void* arg);
void* baggage_processor(void* arg);
void generate_bag(Bag* bag);
void process_bag(Bag* bag);

int main() {
    pthread_t producers[2], processors[NUM_CONVEYORS];
    int conveyor_ids[NUM_CONVEYORS];

    // Initialize semaphores
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&empty[i], 0, MAX_BAGS);
        sem_init(&full[i], 0, 0);
        sem_init(&mutex[i], 0, 1);
        conveyor_ids[i] = i;
    }

    // Create producer threads
    for (int i = 0; i < 2; i++) {
        pthread_create(&producers[i], NULL, baggage_producer, NULL);
    }

    // Create processor threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&processors[i], NULL, baggage_processor, &conveyor_ids[i]);
    }

    // Join threads
    for (int i = 0; i < 2; i++) {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(processors[i], NULL);
    }

    // Destroy semaphores
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&empty[i]);
        sem_destroy(&full[i]);
        sem_destroy(&mutex[i]);
    }

    return 0;
}

void* baggage_producer(void* arg) {
    while (1) {
        for (int i = 0; i < NUM_CONVEYORS; i++) {
            Bag new_bag;
            generate_bag(&new_bag);

            sem_wait(&empty[i]);
            sem_wait(&mutex[i]);

            conveyor_belts[i][belt_count[i]] = new_bag;
            printf("Producer put bag %d of weight %d on conveyor %d\n", new_bag.id, new_bag.weight, i);
            belt_count[i]++;

            sem_post(&mutex[i]);
            sem_post(&full[i]);

            sleep(rand() % 2 + 1); // Random delay before next bag
        }
    }
    return NULL;
}

void* baggage_processor(void* arg) {
    int conveyor_id = *(int*)arg;
    while (1) {
        Bag bag;

        sem_wait(&full[conveyor_id]);
        sem_wait(&mutex[conveyor_id]);

        // Process the last bag in the conveyor
        belt_count[conveyor_id]--;
        bag = conveyor_belts[conveyor_id][belt_count[conveyor_id]];
        printf("Processor on conveyor %d processing bag %d of weight %d\n", conveyor_id, bag.id, bag.weight);

        process_bag(&bag); // Process bag (can be an unloader)

        sem_post(&mutex[conveyor_id]);
        sem_post(&empty[conveyor_id]);

        sleep(rand() % 3 + 1); // Random time to process bag
    }
    return NULL;
}

void generate_bag(Bag* bag) {
    bag->id = rand() % 1000; // Unique bag ID
    bag->weight = rand() % 50 + 1; // Weight between 1 and 50kg
    bag->state = 0; // Initially waiting
}

void process_bag(Bag* bag) {
    bag->state = 2; // Mark bag as delivered
    printf("Bag %d processed and delivered\n", bag->id);
}