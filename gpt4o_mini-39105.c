//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_CONVEYORS 5
#define MAX_QUEUE 10

typedef struct {
    int id;
    int processed; // Bag processed or not
} Bag;

typedef struct {
    Bag bags[MAX_BAGS];
    int start, end, count;
    sem_t full, empty;
    pthread_mutex_t mutex;
} BaggageQueue;

BaggageQueue queue;

void initQueue(BaggageQueue *q) {
    q->start = q->end = q->count = 0;
    sem_init(&q->full, 0, 0);
    sem_init(&q->empty, 0, MAX_QUEUE);
    pthread_mutex_init(&q->mutex, NULL);
}

void enqueue(BaggageQueue *q, Bag bag) {
    sem_wait(&q->empty);
    pthread_mutex_lock(&q->mutex);

    q->bags[q->end] = bag;
    q->end = (q->end + 1) % MAX_BAGS;
    q->count++;

    pthread_mutex_unlock(&q->mutex);
    sem_post(&q->full);
}

Bag dequeue(BaggageQueue *q) {
    sem_wait(&q->full);
    pthread_mutex_lock(&q->mutex);

    Bag bag = q->bags[q->start];
    q->start = (q->start + 1) % MAX_BAGS;
    q->count--;

    pthread_mutex_unlock(&q->mutex);
    sem_post(&q->empty);
    
    return bag;
}

void *baggageProducer(void *arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        Bag bag;
        bag.id = i + 1;
        bag.processed = 0;

        printf("Producing bag %d\n", bag.id);
        enqueue(&queue, bag);
        
        sleep(rand() % 3);  // Simulate time taken to produce bags
    }
    return NULL;
}

void *baggageProcessor(void *arg) {
    int id = *(int *)arg;

    while (1) {
        Bag bag = dequeue(&queue);
        printf("Processor %d processing bag %d\n", id, bag.id);
        
        // Simulate processing time
        sleep(rand() % 4);  
        bag.processed = 1;
        
        printf("Processor %d finished bag %d\n", id, bag.id);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    initQueue(&queue);

    pthread_t producer;
    pthread_t processors[MAX_CONVEYORS];
    int processor_ids[MAX_CONVEYORS];

    pthread_create(&producer, NULL, baggageProducer, NULL);

    for (int i = 0; i < MAX_CONVEYORS; i++) {
        processor_ids[i] = i + 1;
        pthread_create(&processors[i], NULL, baggageProcessor, &processor_ids[i]);
    }

    pthread_join(producer, NULL);
    // Join processor threads (will run indefinitely)
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        pthread_join(processors[i], NULL);
    }

    return 0;
}