//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE 10
#define NUM_HANDLERS 3
#define MAX_CAPACITY 5

typedef struct {
    int id;
    int baggage_counter;
} Baggage;

typedef struct {
    Baggage baggage[NUM_BAGGAGE];
    int front;
    int rear;
    int size;
    sem_t empty;
    sem_t full;
    pthread_mutex_t mutex;
} BaggageQueue;

BaggageQueue queue;

void* baggage_handler(void* arg) {
    int handler_id = *((int*) arg);
    while (1) {
        sem_wait(&queue.full);
        pthread_mutex_lock(&queue.mutex);
        
        Baggage b = queue.baggage[queue.front];
        queue.front = (queue.front + 1) % NUM_BAGGAGE;
        queue.size--;
        
        printf("Handler %d is processing Baggage %d\n", handler_id, b.id);
        
        pthread_mutex_unlock(&queue.mutex);
        sem_post(&queue.empty);
        
        sleep(rand() % 3 + 1); // Simulate processing time
    }
}

void* baggage_arrival(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        Baggage b;
        b.id = i + 1;
        
        sem_wait(&queue.empty);
        pthread_mutex_lock(&queue.mutex);
        
        queue.baggage[queue.rear] = b;
        queue.rear = (queue.rear + 1) % NUM_BAGGAGE;
        queue.size++;
        
        printf("Baggage %d has arrived\n", b.id);
        
        pthread_mutex_unlock(&queue.mutex);
        sem_post(&queue.full);
        
        sleep(rand() % 2 + 1); // Simulate arrival time
    }
}

int main() {
    pthread_t handlers[NUM_HANDLERS];
    pthread_t arrivers;
    
    queue.front = 0;
    queue.rear = 0;
    queue.size = 0;
    
    sem_init(&queue.empty, 0, MAX_CAPACITY);
    sem_init(&queue.full, 0, 0);
    pthread_mutex_init(&queue.mutex, NULL);

    int handler_ids[NUM_HANDLERS];
    for (int i = 0; i < NUM_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }
    
    pthread_create(&arrivers, NULL, baggage_arrival, NULL);
    
    pthread_join(arrivers, NULL);
    
    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
    }
    
    sem_destroy(&queue.empty);
    sem_destroy(&queue.full);
    pthread_mutex_destroy(&queue.mutex);
    
    return 0;
}