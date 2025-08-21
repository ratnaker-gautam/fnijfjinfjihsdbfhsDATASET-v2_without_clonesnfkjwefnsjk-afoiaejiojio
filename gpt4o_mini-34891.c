//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_CLAIMS 5
#define NUM_BAGGAGE 20

sem_t baggageClaimSem[NUM_BAGGAGE_CLAIMS];
pthread_mutex_t mutex;

typedef struct {
    int id;
    int claimNumber;
} Baggage;

Baggage baggagePool[NUM_BAGGAGE];

void* baggageClaim(void* arg) {
    int claimNumber = *(int*)arg;

    for (int i = 0; i < NUM_BAGGAGE; i++) {
        // Wait for baggage claim availability
        sem_wait(&baggageClaimSem[claimNumber]);

        pthread_mutex_lock(&mutex);
        if (baggagePool[i].claimNumber == claimNumber) {
            printf("Claiming baggage ID: %d from claim number: %d\n",
                    baggagePool[i].id, claimNumber);
            baggagePool[i].claimNumber = -1;  // Mark as claimed
        }
        pthread_mutex_unlock(&mutex);

        // Simulating claim processing time
        sleep(rand() % 3 + 1);

        // Release claim
        sem_post(&baggageClaimSem[claimNumber]);
    }
    return NULL;
}

void* baggageArrival(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        int claimNumber = rand() % NUM_BAGGAGE_CLAIMS;

        pthread_mutex_lock(&mutex);
        baggagePool[i].id = i;
        baggagePool[i].claimNumber = claimNumber;
        printf("Baggage ID: %d arrives at claim number: %d\n",
                baggagePool[i].id, claimNumber);
        pthread_mutex_unlock(&mutex);

        // Simulating baggage arrival time
        sleep(rand() % 2 + 1);
    }
    return NULL;
}

int main() {
    pthread_t claimThreads[NUM_BAGGAGE_CLAIMS];
    pthread_t baggageThread;

    // Initialize semaphore and mutex
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        sem_init(&baggageClaimSem[i], 0, 1); // 1 means one baggage claim available
    }
    pthread_mutex_init(&mutex, NULL);

    // Start baggage arrival thread
    pthread_create(&baggageThread, NULL, baggageArrival, NULL);

    // Start baggage claim threads
    int claimNumbers[NUM_BAGGAGE_CLAIMS];
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        claimNumbers[i] = i;
        pthread_create(&claimThreads[i], NULL, baggageClaim, &claimNumbers[i]);
    }

    // Wait for threads to finish
    pthread_join(baggageThread, NULL);
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        pthread_join(claimThreads[i], NULL);
    }

    // Clean up semaphores and mutex
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        sem_destroy(&baggageClaimSem[i]);
    }
    pthread_mutex_destroy(&mutex);

    printf("All baggage claimed and handled successfully!\n");
    return 0;
}