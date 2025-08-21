//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

#define NUM_BAGGAGE_CLAIMS 5
#define NUM_BAGGAGE_HANDLERS 3
#define MAX_BAGS 10
#define NUM_BAGS_TO_PROCESS 20

typedef struct {
    int id;
    char description[50];
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
    sem_t semaphore;
} BaggageClaim;

BaggageClaim baggageClaims[NUM_BAGGAGE_CLAIMS];

void* baggageHandler(void* arg) {
    int handlerID = *((int*)arg);
    int bagIndex;
    
    while(1) {
        for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
            if (sem_trywait(&baggageClaims[i].semaphore) == 0) {
                // We got access to this baggage claim
                if (baggageClaims[i].count > 0) {
                    bagIndex = --baggageClaims[i].count;
                    printf("Handler %d is processing baggage %s from claim %d\n", handlerID, baggageClaims[i].bags[bagIndex].description, i);
                    sleep(1);  // Simulating processing time
                }
                sem_post(&baggageClaims[i].semaphore);
            }
        }

        // Check if all baggage has been processed
        int allProcessed = 1;
        for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
            if (baggageClaims[i].count > 0) {
                allProcessed = 0;
                break;
            }
        }
        if (allProcessed) {
            printf("All baggage processed. Handler %d is done.\n", handlerID);
            pthread_exit(NULL);
        }
    }
}

void* baggageProducer(void* arg) {
    for (int i = 0; i < NUM_BAGS_TO_PROCESS; i++) {
        int claimIndex = rand() % NUM_BAGGAGE_CLAIMS;
        sem_wait(&baggageClaims[claimIndex].semaphore);

        // Check if there's space for more bags
        if (baggageClaims[claimIndex].count < MAX_BAGS) {
            Baggage newBag;
            newBag.id = i;
            snprintf(newBag.description, sizeof(newBag.description), "Bag %d", i);
            baggageClaims[claimIndex].bags[baggageClaims[claimIndex].count++] = newBag;
            printf("Produced %s for claim %d\n", newBag.description, claimIndex);
        }

        sem_post(&baggageClaims[claimIndex].semaphore);
        sleep(1);  // Simulating production time
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize baggage claims
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        baggageClaims[i].count = 0;
        sem_init(&baggageClaims[i].semaphore, 0, 1);
    }

    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t producer;

    // Create baggage handlers
    int handlerIDs[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIDs[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIDs[i]);
    }

    // Create baggage producer
    pthread_create(&producer, NULL, baggageProducer, NULL);

    // Wait for the producer to finish
    pthread_join(producer, NULL);

    // Wait for all handlers to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Clean up and exit
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        sem_destroy(&baggageClaims[i].semaphore);
    }

    printf("Baggage handling simulation finished.\n");
    return 0;
}