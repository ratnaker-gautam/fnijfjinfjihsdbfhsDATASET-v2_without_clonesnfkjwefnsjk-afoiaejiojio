//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_BAGGAGE_HANDLERS 3

sem_t available_bags;
sem_t mutex;

int bags[MAX_BAGS];
int bag_count = 0;

void* baggage_handler(void* arg) {
    int handler_id = *(int*)arg;

    while(1) {
        sem_wait(&available_bags);
        sem_wait(&mutex);

        if (bag_count > 0) {
            int bag_id = bags[--bag_count];
            printf("Baggage Handler %d is handling Bag #%d\n", handler_id, bag_id);
            sem_post(&mutex);
            sleep(rand() % 3 + 1); // Simulate time taken to handle the bag
            printf("Baggage Handler %d finished handling Bag #%d\n", handler_id, bag_id);
            sem_post(&available_bags);
        } else {
            sem_post(&mutex);
            sleep(1); // No bags available, so wait a moment
        }
    }
    return NULL;
}

void* bag_producer(void* arg) {
    while(1) {
        if (bag_count < MAX_BAGS) {
            sem_wait(&mutex);
            int bag_id = rand() % 1000; // Generate a random Bag ID
            bags[bag_count++] = bag_id;
            printf("A new bag with ID #%d has arrived!\n", bag_id);
            sem_post(&mutex);
            sem_post(&available_bags);
        } else {
            printf("All baggage slots full! Waiting to offload existing bags...\n");
        }
        sleep(rand() % 2 + 1); // Simulate time between bag arrivals
    }
    return NULL;
}

int main() {
    srand(time(0));
    pthread_t producers, handlers[NUM_BAGGAGE_HANDLERS];
    
    sem_init(&available_bags, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&producers, NULL, bag_producer, NULL);

    int handler_ids[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }

    pthread_join(producers, NULL);
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    sem_destroy(&available_bags);
    sem_destroy(&mutex);

    return 0;
}