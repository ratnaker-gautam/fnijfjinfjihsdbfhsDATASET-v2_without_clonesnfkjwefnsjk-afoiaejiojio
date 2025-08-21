//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 5
#define NUM_TERMINALS 3

sem_t baggageSem;
pthread_mutex_t baggageMutex;
int baggageCount[NUM_TERMINALS] = {0};

void* terminal(void* arg) {
    int terminalId = *(int*)arg;

    while (1) {
        // Simulate the baggage generation
        sleep(rand() % 5 + 1);
        
        pthread_mutex_lock(&baggageMutex);
        if (baggageCount[terminalId] < MAX_BAGGAGE) {
            baggageCount[terminalId]++;
            printf("Terminal %d: Baggage added. Current count: %d\n", terminalId, baggageCount[terminalId]);
            sem_post(&baggageSem);
        } else {
            printf("Terminal %d: Baggage limit reached. Waiting to offload.\n", terminalId);
        }
        pthread_mutex_unlock(&baggageMutex);
    }

    return NULL;
}

void* baggageHandler(void* arg) {
    while (1) {
        sem_wait(&baggageSem);
        int terminalId = rand() % NUM_TERMINALS;

        pthread_mutex_lock(&baggageMutex);
        if (baggageCount[terminalId] > 0) {
            baggageCount[terminalId]--;
            printf("Baggage Handler: Offloaded baggage from Terminal %d. Remaining: %d\n", terminalId, baggageCount[terminalId]);
        }
        pthread_mutex_unlock(&baggageMutex);

        sleep(rand() % 3 + 1); // Simulate time taken to offload
    }

    return NULL;
}

int main() {
    pthread_t terminals[NUM_TERMINALS];
    pthread_t handlerThread;
    int terminalIds[NUM_TERMINALS];

    // Initialize semaphore and mutex
    sem_init(&baggageSem, 0, 0);
    pthread_mutex_init(&baggageMutex, NULL);

    // Seed random number generator
    srand(time(NULL));

    // Create terminal threads
    for (int i = 0; i < NUM_TERMINALS; ++i) {
        terminalIds[i] = i;
        pthread_create(&terminals[i], NULL, terminal, &terminalIds[i]);
    }

    // Create baggage handler thread
    pthread_create(&handlerThread, NULL, baggageHandler, NULL);
    
    // Run for a certain duration (e.g., 30 seconds)
    sleep(30);

    // Cleanup: Cancel threads and join
    for (int i = 0; i < NUM_TERMINALS; ++i) {
        pthread_cancel(terminals[i]);
    }
    pthread_cancel(handlerThread);
    
    for (int i = 0; i < NUM_TERMINALS; ++i) {
        pthread_join(terminals[i], NULL);
    }
    pthread_join(handlerThread, NULL);

    // Destroy semaphore and mutex
    sem_destroy(&baggageSem);
    pthread_mutex_destroy(&baggageMutex);

    printf("Baggage handling simulation finished.\n");
    return 0;
}