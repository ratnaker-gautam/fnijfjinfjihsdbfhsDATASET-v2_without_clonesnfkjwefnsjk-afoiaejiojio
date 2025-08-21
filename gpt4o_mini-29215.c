//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

#define MAX_BAGS 5
#define MAX_CONVEYOR 3

sem_t empty_slots;
sem_t full_slots;
pthread_mutex_t mutex;
char* conveyor_belt[MAX_CONVEYOR];
int front = 0, rear = 0, bag_count = 0;

void* baggage_producer(void* id) {
    int producer_id = *((int*)id);
    for (int i = 0; i < MAX_BAGS; i++) {
        char* bag = (char*)malloc(20 * sizeof(char));
        snprintf(bag, 20, "Bag-%d-P%d", i, producer_id);
        
        sem_wait(&empty_slots);
        pthread_mutex_lock(&mutex);
        
        conveyor_belt[rear] = bag;
        rear = (rear + 1) % MAX_CONVEYOR;
        bag_count++;
        printf("Producer %d added %s to conveyor.\n", producer_id, bag);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&full_slots);
        
        sleep(rand() % 3); // simulate time taken to produce
    }
    return NULL;
}

void* baggage_consumer(void* id) {
    int consumer_id = *((int*)id);
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&mutex);
        
        char* bag = conveyor_belt[front];
        front = (front + 1) % MAX_CONVEYOR;
        bag_count--;
        printf("Consumer %d retrieved %s from conveyor.\n", consumer_id, bag);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&empty_slots);
        
        sleep(rand() % 2); // simulate time taken to process
        free(bag); // free the allocated bag memory
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t producers[2], consumers[2];
    int producer_ids[2] = {1, 2};
    int consumer_ids[2] = {1, 2};

    sem_init(&empty_slots, 0, MAX_CONVEYOR);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < 2; i++) {
        pthread_create(&producers[i], NULL, baggage_producer, &producer_ids[i]);
        pthread_create(&consumers[i], NULL, baggage_consumer, &consumer_ids[i]);
    }

    for (int i = 0; i < 2; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&mutex);

    printf("All baggage processing completed successfully!\n");
    return 0;
}