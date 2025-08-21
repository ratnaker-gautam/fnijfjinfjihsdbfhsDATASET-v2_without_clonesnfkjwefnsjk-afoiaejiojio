//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_BAGS 10
#define BAG_NAME_SIZE 20
#define SIMULATION_TIME 20

typedef struct {
    char name[BAG_NAME_SIZE];
    int weight; // in kg
    bool is_ripe; // imaginary quality that makes bags more fantastical
} Baggage;

Baggage baggage_pool[MAX_BAGS];
sem_t baggage_semaphore;
pthread_mutex_t mutex;

void *baggage_creator(void *arg) {
    for (int i = 0; i < SIMULATION_TIME; i++) {
        sleep(1);
        pthread_mutex_lock(&mutex);
        if (baggage_pool[i % MAX_BAGS].weight == 0) {
            snprintf(baggage_pool[i % MAX_BAGS].name, BAG_NAME_SIZE, "BAG_%d", i);
            baggage_pool[i % MAX_BAGS].weight = rand() % 30 + 1; // weight between 1 and 30 kg
            baggage_pool[i % MAX_BAGS].is_ripe = rand() % 2;
            printf("A surreal bag has emerged: %s weighing %dkg, ripe: %s\n",
                   baggage_pool[i % MAX_BAGS].name, baggage_pool[i % MAX_BAGS].weight,
                   baggage_pool[i % MAX_BAGS].is_ripe ? "yes" : "no");
            sem_post(&baggage_semaphore);
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *baggage_handler(void *arg) {
    while (true) {
        sem_wait(&baggage_semaphore);
        pthread_mutex_lock(&mutex);
        for (int i = 0; i < MAX_BAGS; i++) {
            if (baggage_pool[i].weight > 0) {
                printf("Handling the bag: %s, weight: %dkg, ripe: %s\n",
                       baggage_pool[i].name, baggage_pool[i].weight,
                       baggage_pool[i].is_ripe ? "yes" : "no");
                baggage_pool[i].weight = 0; // mark as handled
                sleep(1); // bask in the surreal experience of handling luggage
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t creator_thread, handler_thread;

    // Initialize semaphore and mutex
    sem_init(&baggage_semaphore, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Start the threads
    pthread_create(&creator_thread, NULL, baggage_creator, NULL);
    pthread_create(&handler_thread, NULL, baggage_handler, NULL);

    // Let the simulation run for a while
    sleep(SIMULATION_TIME + 5);

    // Cleanup threads
    pthread_cancel(handler_thread);
    pthread_cancel(creator_thread);
    pthread_join(handler_thread, NULL);
    pthread_join(creator_thread, NULL);
    
    // Destroy semaphore and mutex
    sem_destroy(&baggage_semaphore);
    pthread_mutex_destroy(&mutex);

    printf("The surreal baggage-handling tale comes to an end.\n");

    return 0;
}