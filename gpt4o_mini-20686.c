//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_PASSENGERS 5

typedef struct {
    int bag_id;
    char owner[50];
} Bag;

Bag bags[MAX_BAGS];
int front = -1, rear = -1;

sem_t empty, full;
pthread_mutex_t lock;

void initQueue() {
    front = rear = -1;
}

int isFull() {
    return (rear + 1) % MAX_BAGS == front;
}

int isEmpty() {
    return front == -1;
}

void enqueue(Bag bag) {
    if (isFull()) {
        printf("Baggage handling system is full!\n");
        return;
    }
    if (isEmpty()) {
        front = 0;
    }
    rear = (rear + 1) % MAX_BAGS;
    bags[rear] = bag;
}

Bag dequeue() {
    Bag bag;
    if (isEmpty()) {
        printf("Queue is empty!\n");
        exit(1);
    }
    
    bag = bags[front];
    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % MAX_BAGS;
    }
    return bag;
}

void* passenger(void* arg) {
    char* passenger_name = (char*)arg;
    for (int i = 0; i < 2; i++) {
        sem_wait(&empty);
        pthread_mutex_lock(&lock);
        
        Bag bag;
        bag.bag_id = i + 1;
        snprintf(bag.owner, sizeof(bag.owner), "%s", passenger_name);
        printf("%s is checking in bag %d\n", passenger_name, bag.bag_id);
        enqueue(bag);
        
        pthread_mutex_unlock(&lock);
        sem_post(&full);
        
        sleep(rand() % 2); // Simulate some time between check-ins
    }
    return NULL;
}

void* baggageHandler(void* arg) {
    for (int i = 0; i < MAX_PASSENGERS * 2; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&lock);
        
        Bag bag = dequeue();
        printf("Baggage handler retrieved bag %d from %s\n", bag.bag_id, bag.owner);
        
        pthread_mutex_unlock(&lock);
        sem_post(&empty);
        
        sleep(1); // Simulate time taken for handling the bag
    }
    return NULL;
}

int main() {
    pthread_t passengers[MAX_PASSENGERS];
    pthread_t handlerThread;
    
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&lock, NULL);
    
    initQueue();
    
    char* passenger_names[MAX_PASSENGERS] = {
        "Alice", "Bob", "Charlie", "David", "Eva"
    };
    
    // Create passenger threads
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_create(&passengers[i], NULL, passenger, passenger_names[i]);
    }
    
    // Create baggage handler thread
    pthread_create(&handlerThread, NULL, baggageHandler, NULL);
    
    // Wait for all passenger threads to finish
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        pthread_join(passengers[i], NULL);
    }
    
    // Wait for the handler thread to finish
    pthread_join(handlerThread, NULL);
    
    printf("All baggage handling completed successfully!\n");
    
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&lock);
    
    return 0;
}