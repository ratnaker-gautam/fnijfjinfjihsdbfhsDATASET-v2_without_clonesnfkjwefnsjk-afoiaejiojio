//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_TERM 3
#define NUM_VANS 2

typedef struct {
    int id;
    int weight;
} Bag;

Bag baggage[MAX_BAGS];
sem_t sem_bags[NUM_TERM];
pthread_mutex_t mutex;

void *terminal(void *arg) {
    int term_id = *((int *) arg);
    for (int i = 0; i < MAX_BAGS; i++) {
        sleep(rand() % 3);
        Bag bag;
        bag.id = i + 1;
        bag.weight = (rand() % 30) + 1; // Random weight between 1 and 30
        printf("Terminal %d: Bag %d with weight %d created\n", term_id, bag.id, bag.weight);
        
        sem_wait(&sem_bags[term_id]);
        pthread_mutex_lock(&mutex);
        baggage[i] = bag; // Put bag into storage
        printf("Terminal %d: Bag %d added to storage\n", term_id, bag.id);
        pthread_mutex_unlock(&mutex);
        sem_post(&sem_bags[term_id]);
    }
    return NULL;
}

void *van(void *arg) {
    int van_id = *((int *) arg);
    for (int i = 0; i < NUM_TERM; i++) {
        for (int j = 0; j < MAX_BAGS; j++) {
            sleep(rand() % 2);
            sem_wait(&sem_bags[i]);
            pthread_mutex_lock(&mutex);
            if (baggage[j].id != 0) {
                printf("Van %d: Collecting Bag %d with weight %d from Terminal %d\n", van_id, baggage[j].id, baggage[j].weight, i);
                baggage[j].id = 0; // Mark as collected
            } else {
                printf("Van %d: No bag to collect at Terminal %d\n", van_id, i);
            }
            pthread_mutex_unlock(&mutex);
            sem_post(&sem_bags[i]);
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    pthread_t terminals[NUM_TERM], vans[NUM_VANS];
    int term_ids[NUM_TERM], van_ids[NUM_VANS];

    // Initialize semaphores and mutex
    for (int i = 0; i < NUM_TERM; i++) {
        sem_init(&sem_bags[i], 0, 1);
        term_ids[i] = i;
    }
    pthread_mutex_init(&mutex, NULL);

    // Create terminal threads
    for (int i = 0; i < NUM_TERM; i++) {
        pthread_create(&terminals[i], NULL, terminal, (void *) &term_ids[i]);
    }

    // Create van threads
    for (int i = 0; i < NUM_VANS; i++) {
        van_ids[i] = i;
        pthread_create(&vans[i], NULL, van, (void *) &van_ids[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < NUM_TERM; i++) {
        pthread_join(terminals[i], NULL);
    }
    for (int i = 0; i < NUM_VANS; i++) {
        pthread_join(vans[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < NUM_TERM; i++) {
        sem_destroy(&sem_bags[i]);
    }
    pthread_mutex_destroy(&mutex);

    printf("Baggage handling simulation complete!\n");
    return 0;
}