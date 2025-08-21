//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGGAGE 10
#define NUM_CONVEYORS 2
#define NUM_SCANNERS 3
#define NUM_BAGGAGE_LOOPS 5

sem_t baggage_semp;
sem_t scanner_semp;
pthread_mutex_t mutex;

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggage_queue[MAX_BAGGAGE];
int baggage_count = 0;

void* baggage_loader(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE_LOOPS; i++) {
        Baggage bag;
        bag.id = i + 1;
        bag.weight = rand() % 21 + 5; // between 5 and 25 kg

        sem_wait(&baggage_semp);
        pthread_mutex_lock(&mutex);

        baggage_queue[baggage_count] = bag;
        baggage_count++;
        printf("Loader loaded baggage ID: %d, Weight: %d kg\n", bag.id, bag.weight);

        pthread_mutex_unlock(&mutex);
        sem_post(&scanner_semp);
        sleep(rand() % 3); // Simulate loading time
    }
    return NULL;
}

void* baggage_scanner(void* arg) {
    while (1) {
        sem_wait(&scanner_semp);
        pthread_mutex_lock(&mutex);

        if (baggage_count > 0) {
            Baggage bag = baggage_queue[--baggage_count];
            printf("Scanner processing baggage ID: %d\n", bag.id);
            sleep(1); // Simulating scanning time
            printf("Scanner completed baggage ID: %d, Weight: %d kg\n", bag.id, bag.weight);
        } else {
            pthread_mutex_unlock(&mutex);
            sem_post(&baggage_semp);
            break;
        }

        pthread_mutex_unlock(&mutex);
        sem_post(&baggage_semp);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t loader_thread;
    pthread_t scanner_threads[NUM_SCANNERS];

    sem_init(&baggage_semp, 0, MAX_BAGGAGE);
    sem_init(&scanner_semp, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&loader_thread, NULL, baggage_loader, NULL);
    
    for (int i = 0; i < NUM_SCANNERS; i++) {
        pthread_create(&scanner_threads[i], NULL, baggage_scanner, NULL);
    }

    pthread_join(loader_thread, NULL);

    // Wait for scanners to finish
    for (int i = 0; i < NUM_SCANNERS; i++) {
        sem_post(&scanner_semp); // Ensure all scanners exit correctly
    }
    for (int i = 0; i < NUM_SCANNERS; i++) {
        pthread_join(scanner_threads[i], NULL);
    }

    sem_destroy(&baggage_semp);
    sem_destroy(&scanner_semp);
    pthread_mutex_destroy(&mutex);

    printf("All baggage processed. The airport is in shock!\n");
    return 0;
}