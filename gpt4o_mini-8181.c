//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGS 10
#define BELT_CAPACITY 5
#define NUM_WORKERS 3

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggageQueue[NUM_BAGS];
int front = 0;
int rear = 0;
sem_t emptySlots;
sem_t fullSlots;
pthread_mutex_t mutex;

void *worker(void *arg);
void *baggageGenerator(void *arg);
void createBaggage(int id, int weight);
void *simulateBaggageHandling();

int main() {
    pthread_t workers[NUM_WORKERS];
    pthread_t baggageGen;

    sem_init(&emptySlots, 0, BELT_CAPACITY);
    sem_init(&fullSlots, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&baggageGen, NULL, baggageGenerator, NULL);

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker, (void *)(intptr_t)i);
    }

    pthread_join(baggageGen, NULL);

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_cancel(workers[i]);
        pthread_join(workers[i], NULL);
    }

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&mutex);

    return 0;
}

void *baggageGenerator(void *arg) {
    for (int i = 0; i < NUM_BAGS; i++) {
        sleep(rand() % 3);  // Simulates the time taken to check in baggage
        int weight = rand() % 30 + 1; // Random weight between 1 and 30
        createBaggage(i + 1, weight);
    }
    return NULL;
}

void createBaggage(int id, int weight) {
    sem_wait(&emptySlots);
    pthread_mutex_lock(&mutex);

    baggageQueue[rear].id = id;
    baggageQueue[rear].weight = weight;
    rear = (rear + 1) % NUM_BAGS;

    printf("Baggage %d with weight %d kg added to the conveyor belt.\n", id, weight);

    pthread_mutex_unlock(&mutex);
    sem_post(&fullSlots);
}

void *worker(void *arg) {
    int workerId = (intptr_t)arg;

    while (1) {
        sem_wait(&fullSlots);
        pthread_mutex_lock(&mutex);

        Baggage bag = baggageQueue[front];
        front = (front + 1) % NUM_BAGS;

        printf("Worker %d is processing baggage %d with weight %d kg.\n", workerId, bag.id, bag.weight);

        pthread_mutex_unlock(&mutex);
        sem_post(&emptySlots);

        sleep(rand() % 2 + 1);  // Simulate processing time
        printf("Worker %d completed baggage %d processing.\n", workerId, bag.id);
    }
    return NULL;
}