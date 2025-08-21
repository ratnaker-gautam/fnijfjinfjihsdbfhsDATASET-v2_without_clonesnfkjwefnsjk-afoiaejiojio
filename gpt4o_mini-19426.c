//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_FLIGHTS 3

typedef struct {
    int id;
    int flight_number;
} Baggage;

Baggage baggage_queue[MAX_BAGS];
int front = 0, rear = 0;
sem_t empty_slots;
sem_t filled_slots;
pthread_mutex_t queue_mutex;
int total_bags = 0;

void* baggage_drop_off(void* arg) {
    int flight_number = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        Baggage bag;
        bag.id = total_bags++;
        bag.flight_number = flight_number;

        sem_wait(&empty_slots);
        pthread_mutex_lock(&queue_mutex);
        
        baggage_queue[rear] = bag;
        rear = (rear + 1) % MAX_BAGS;
        
        printf("Baggage %d for Flight %d dropped off\n", bag.id, flight_number);
        
        pthread_mutex_unlock(&queue_mutex);
        sem_post(&filled_slots);
        
        sleep(rand() % 2 + 1); // simulate time taken to drop off a bag
    }
    
    return NULL;
}

void* baggage_sorting(void* arg) {
    while (total_bags < 15) { // Stop when we have 15 bags in total
        sem_wait(&filled_slots);
        pthread_mutex_lock(&queue_mutex);
        
        Baggage bag = baggage_queue[front];
        front = (front + 1) % MAX_BAGS;
        
        printf("Sorting Baggage %d for Flight %d\n", bag.id, bag.flight_number);
        
        pthread_mutex_unlock(&queue_mutex);
        sem_post(&empty_slots);
        
        // Simulate the sorting time based on flight number
        sleep(bag.flight_number);
    }
    
    return NULL;
}

int main() {
    pthread_t drop_off_threads[NUM_FLIGHTS];
    pthread_t sorting_thread;
    int flight_numbers[NUM_FLIGHTS] = {0, 1, 2};

    sem_init(&empty_slots, 0, MAX_BAGS);
    sem_init(&filled_slots, 0, 0);
    pthread_mutex_init(&queue_mutex, NULL);

    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_create(&drop_off_threads[i], NULL, baggage_drop_off, &flight_numbers[i]);
    }

    pthread_create(&sorting_thread, NULL, baggage_sorting, NULL);

    for (int i = 0; i < NUM_FLIGHTS; i++) {
        pthread_join(drop_off_threads[i], NULL);
    }

    pthread_join(sorting_thread, NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&filled_slots);
    pthread_mutex_destroy(&queue_mutex);

    printf("All baggage processed successfully!\n");
    return 0;
}