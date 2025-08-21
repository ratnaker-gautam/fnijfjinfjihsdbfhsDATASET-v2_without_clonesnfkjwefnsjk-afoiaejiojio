//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_BAGGAGE_HANDLERS 2

typedef struct {
    int id;
    char *status;
    pthread_mutex_t lock;
} Bag;

Bag baggage[MAX_BAGS];
sem_t empty_slots;
sem_t filled_slots;

void *put_bag(void *param) {
    int *id = (int *)param;
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&empty_slots);
        pthread_mutex_lock(&baggage[i].lock);
        
        baggage[i].id = *id;
        baggage[i].status = "Loaded into conveyor";
        printf("Bag %d: %s\n", baggage[i].id, baggage[i].status);
        
        pthread_mutex_unlock(&baggage[i].lock);
        sem_post(&filled_slots);
        sleep(rand() % 3 + 1); // Simulate time taken to load a bag
    }
    return NULL;
}

void *handle_bag(void *param) {
    int handler_id = *((int *)param);
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&filled_slots);
        pthread_mutex_lock(&baggage[i].lock);
        
        printf("Handler %d is processing Bag %d\n", handler_id, baggage[i].id);
        baggage[i].status = "Processed and sent to destination";
        printf("Bag %d: %s\n", baggage[i].id, baggage[i].status);
        
        pthread_mutex_unlock(&baggage[i].lock);
        sem_post(&empty_slots);
        sleep(rand() % 2 + 1); // Simulate time taken to handle a bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t bag_loader;

    for (int i = 0; i < MAX_BAGS; i++) {
        baggage[i].id = -1;
        baggage[i].status = "Waiting";
        pthread_mutex_init(&baggage[i].lock, NULL);
    }

    sem_init(&empty_slots, 0, MAX_BAGS);
    sem_init(&filled_slots, 0, 0);

    int handler_ids[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, handle_bag, &handler_ids[i]);
    }

    int loader_id = 1;
    pthread_create(&bag_loader, NULL, put_bag, &loader_id);

    pthread_join(bag_loader, NULL);
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_mutex_destroy(&baggage[i].lock);
    }

    sem_destroy(&empty_slots);
    sem_destroy(&filled_slots);

    printf("All bags processed successfully!\n");
    return 0;
}