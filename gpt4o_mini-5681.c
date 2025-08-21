//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define NUM_BAGGAGE_HANDLERS 3
#define QUEUE_LENGTH 5

// Structure to represent a baggage
typedef struct {
    int id;
    int weight; // in kilograms
} Baggage;

// Queue structure for baggage
typedef struct {
    Baggage baggage[QUEUE_LENGTH];
    int front;
    int rear;
    int count;
} BaggageQueue;

BaggageQueue queue;
sem_t queueSemaphore;
pthread_mutex_t queueMutex;

void initQueue() {
    queue.front = 0;
    queue.rear = 0;
    queue.count = 0;
}

int isFull() {
    return queue.count == QUEUE_LENGTH;
}

int isEmpty() {
    return queue.count == 0;
}

void enqueue(Baggage bag) {
    if (isFull()) {
        printf("Queue is full. Baggage %d cannot be added.\n", bag.id);
        return;
    }
    queue.baggage[queue.rear] = bag;
    queue.rear = (queue.rear + 1) % QUEUE_LENGTH;
    queue.count++;
    printf("Baggage %d with weight %d added to the queue.\n", bag.id, bag.weight);
}

Baggage dequeue() {
    Baggage bag = { .id = -1, .weight = 0 }; // return an invalid baggage if empty
    if (isEmpty()) {
        printf("Queue is empty. No baggage to remove.\n");
        return bag;
    }
    bag = queue.baggage[queue.front];
    queue.front = (queue.front + 1) % QUEUE_LENGTH;
    queue.count--;
    printf("Baggage %d with weight %d removed from the queue.\n", bag.id, bag.weight);
    return bag;
}

void* baggageHandler(void* arg) {
    int handlerId = *((int*)arg);
    while (1) {
        sem_wait(&queueSemaphore);
        pthread_mutex_lock(&queueMutex);
        
        Baggage bag = dequeue();
        
        pthread_mutex_unlock(&queueMutex);
        sem_post(&queueSemaphore);

        if (bag.id != -1) { // Valid baggage
            printf("Handler %d is processing baggage %d with weight %d...\n", handlerId, bag.id, bag.weight);
            sleep(rand() % 3 + 1); // Simulate processing time
            printf("Handler %d finished processing baggage %d.\n", handlerId, bag.id);
        }

        sleep(rand() % 2); // Adding some delay between checks
    }
    return NULL;
}

void* baggageProducer(void* arg) {
    for (int i = 1; i <= MAX_BAGGAGE; i++) {
        // Create a new baggage
        Baggage bag = { .id = i, .weight = rand() % 50 + 1 };
        
        sem_wait(&queueSemaphore);
        pthread_mutex_lock(&queueMutex);
        
        enqueue(bag);

        pthread_mutex_unlock(&queueMutex);
        sem_post(&queueSemaphore);
        
        sleep(rand() % 3); // Simulate time between baggage arrivals
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize queue and semaphores
    initQueue();
    sem_init(&queueSemaphore, 0, 1);
    pthread_mutex_init(&queueMutex, NULL);
    
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t producer;

    // Start baggage producer
    pthread_create(&producer, NULL, baggageProducer, NULL);

    // Start baggage handlers
    int handlerIds[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }

    // Wait for the producer to finish
    pthread_join(producer, NULL);
    
    // In a real scenario, we would have a way to stop the handlers too
    // Here we shall not join the handler threads, so they will continue to run.
    
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    sem_destroy(&queueSemaphore);
    pthread_mutex_destroy(&queueMutex);
    
    return 0;
}