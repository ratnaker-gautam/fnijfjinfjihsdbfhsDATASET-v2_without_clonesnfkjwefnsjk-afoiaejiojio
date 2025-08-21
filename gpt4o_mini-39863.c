//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGGAGE 10

typedef struct {
    int id;
    bool isCheckedIn;
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int baggageCount = 0;
sem_t full, empty;
pthread_mutex_t mutex;

void* checkInBaggage(void* arg) {
    int baggageId = *(int*)arg;

    // Simulate checking in baggage
    sleep(rand() % 3 + 1);
    
    // Acquire empty slot in the queue
    sem_wait(&empty);
    pthread_mutex_lock(&mutex);

    baggageQueue[baggageCount].id = baggageId;
    baggageQueue[baggageCount].isCheckedIn = true;
    baggageCount++;
    printf("Baggage %d has been checked in. Total checked in: %d\n", baggageId, baggageCount);

    pthread_mutex_unlock(&mutex);
    sem_post(&full);
    return NULL;
}

void* processBaggage(void* arg) {
    while (true) {
        // Wait for baggage to process
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        if (baggageCount > 0) {
            baggageCount--;
            int baggageId = baggageQueue[baggageCount].id;
            printf("Processing baggage %d. Remaining baggage in the queue: %d\n", baggageId, baggageCount);
            pthread_mutex_unlock(&mutex);
            // Simulate processing time
            sleep(rand() % 3 + 1);
        } else {
            pthread_mutex_unlock(&mutex);
        }

        sem_post(&empty);
    }
}

int main() {
    srand(time(NULL));
    pthread_t checkInThreads[10];
    pthread_t processingThread;
    int baggageIds[10];
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, MAX_BAGGAGE);
    pthread_mutex_init(&mutex, NULL);

    // Creating baggage check-in threads
    for (int i = 0; i < 10; i++) {
        baggageIds[i] = i + 1;
        pthread_create(&checkInThreads[i], NULL, checkInBaggage, &baggageIds[i]);
    }

    // Creating a processing thread
    pthread_create(&processingThread, NULL, processBaggage, NULL);

    // Wait for all check-in threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(checkInThreads[i], NULL);
    }

    // Allow processing to complete for a short period
    sleep(5);
    
    // End the processing thread
    pthread_cancel(processingThread);
    pthread_join(processingThread, NULL);

    // Cleanup
    sem_destroy(&full);
    sem_destroy(&empty);
    pthread_mutex_destroy(&mutex);
    printf("Baggage handling simulation complete.\n");

    return 0;
}