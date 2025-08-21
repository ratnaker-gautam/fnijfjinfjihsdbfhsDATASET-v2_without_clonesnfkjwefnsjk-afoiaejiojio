//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 5
#define NUM_CONVEYORS 2

typedef struct {
    int bag_id;
    char destination[50];
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int count;
    sem_t mutex;
    sem_t slots;
} ConveyorBelt;

ConveyorBelt conveyor[NUM_CONVEYORS];

void *producer(void *arg) {
    int conveyor_id = *(int *)arg;
    for (int i = 0; i < 10; i++) {
        sleep(rand() % 3);
        sem_wait(&conveyor[conveyor_id].slots);
        sem_wait(&conveyor[conveyor_id].mutex);

        Bag new_bag;
        new_bag.bag_id = i;
        snprintf(new_bag.destination, sizeof(new_bag.destination), "Dest_%d", rand() % 5);

        conveyor[conveyor_id].bags[conveyor[conveyor_id].count++] = new_bag;
        printf("Producer on conveyor %d: Bag %d for %s added!\n", conveyor_id, new_bag.bag_id, new_bag.destination);

        sem_post(&conveyor[conveyor_id].mutex);
        sem_post(&conveyor[conveyor_id].slots);
    }
    return NULL;
}

void *consumer(void *arg) {
    int conveyor_id = *(int *)arg;
    for (int i = 0; i < 10; i++) {
        sleep(rand() % 4);
        sem_wait(&conveyor[conveyor_id].slots);
        sem_wait(&conveyor[conveyor_id].mutex);
        
        if (conveyor[conveyor_id].count > 0) {
            Bag bag_to_process = conveyor[conveyor_id].bags[--conveyor[conveyor_id].count];
            printf("Consumer on conveyor %d: Processing Bag %d for %s...\n", conveyor_id, bag_to_process.bag_id, bag_to_process.destination);
        } else {
            printf("Consumer on conveyor %d: No bags to process!\n", conveyor_id);
        }
        
        sem_post(&conveyor[conveyor_id].mutex);
        sem_post(&conveyor[conveyor_id].slots);
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor[i].count = 0;
        sem_init(&conveyor[i].mutex, 0, 1);
        sem_init(&conveyor[i].slots, 0, MAX_BAGS);
    }

    pthread_t producers[NUM_CONVEYORS];
    pthread_t consumers[NUM_CONVEYORS];
    int conveyor_ids[NUM_CONVEYORS];

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyor_ids[i] = i;
        pthread_create(&producers[i], NULL, producer, &conveyor_ids[i]);
        pthread_create(&consumers[i], NULL, consumer, &conveyor_ids[i]);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor[i].mutex);
        sem_destroy(&conveyor[i].slots);
    }

    printf("Baggage handling simulation complete!\n");
    return 0;
}