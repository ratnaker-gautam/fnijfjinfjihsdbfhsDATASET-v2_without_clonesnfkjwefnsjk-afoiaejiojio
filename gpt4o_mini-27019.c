//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_FLIGHTS 3

typedef struct {
    int bagID;
    char owner[30];
} Bag;

Bag baggageQueue[MAX_BAGS];
int bagCount = 0;

sem_t semaphore;
pthread_mutex_t mutex;

void* checkInBag(void* arg) {
    Bag bag;
    snprintf(bag.owner, sizeof(bag.owner), "Owner %d", *(int*)arg);
    bag.bagID = *(int*)arg;

    pthread_mutex_lock(&mutex);
    if (bagCount < MAX_BAGS) {
        baggageQueue[bagCount++] = bag;
        printf("Bag Checked In: ID=%d Owner=%s\n", bag.bagID, bag.owner);
    } else {
        printf("Bag Check-In Failed: ID=%d Owner=%s - Queue Full\n", bag.bagID, bag.owner);
    }
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

void* loadBag(void* arg) {
    while(1) {
        sem_wait(&semaphore);
        
        pthread_mutex_lock(&mutex);
        if (bagCount > 0) {
            Bag bag = baggageQueue[--bagCount];
            printf("Bag Loaded: ID=%d Owner=%s - safely aboard the flight!\n", bag.bagID, bag.owner);
        } else {
            printf("No bags to load at the moment!\n");
        }
        pthread_mutex_unlock(&mutex);

        sleep(2); // Simulate loading time
    }
    return NULL;
}

void* unloadBag(void* arg) {
    while(1) {
        pthread_mutex_lock(&mutex);
        if (bagCount < MAX_BAGS) {
            Bag bag;
            snprintf(bag.owner, sizeof(bag.owner), "Owner %d", bagCount + 1);
            bag.bagID = bagCount + 1;
            baggageQueue[bagCount++] = bag;

            printf("Bag Unloaded: ID=%d Owner=%s - with utmost care!\n", bag.bagID, bag.owner);
            sem_post(&semaphore);
        } else {
            printf("No bags being unloaded at the moment!\n");
        }
        pthread_mutex_unlock(&mutex);

        sleep(3); // Simulate unloading time
    }
    return NULL;
}

int main() {
    pthread_t checkinThreads[MAX_FLIGHTS];
    pthread_t loaderThread, unloaderThread;
    int bagIDs[MAX_FLIGHTS];

    sem_init(&semaphore, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        bagIDs[i] = i + 1; // Bag IDs start at 1
        pthread_create(&checkinThreads[i], NULL, checkInBag, (void*)&bagIDs[i]);
    }

    pthread_create(&loaderThread, NULL, loadBag, NULL);
    pthread_create(&unloaderThread, NULL, unloadBag, NULL);

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        pthread_join(checkinThreads[i], NULL);
    }

    // Allow loader and unloader threads to run for a while
    sleep(10);

    // Cleanup
    sem_destroy(&semaphore);
    pthread_mutex_destroy(&mutex);

    printf("All baggage handled with gratitude! Thank you for flying with us!\n");
    
    return 0;
}