//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define MAX_BAG_LENGTH 20

typedef struct {
    char bags[MAX_BAGS][MAX_BAG_LENGTH];
    int count;
    sem_t semEmpty;
    sem_t semFull;
    pthread_mutex_t mutex;
} BaggageHandler;

BaggageHandler handler;

void* loadBags(void* arg) {
    for (int i = 0; i < 15; i++) {
        char bag[MAX_BAG_LENGTH];
        snprintf(bag, MAX_BAG_LENGTH, "Bag_%d", i + 1);

        sem_wait(&handler.semEmpty);
        pthread_mutex_lock(&handler.mutex);
        
        if (handler.count < MAX_BAGS) {
            strcpy(handler.bags[handler.count], bag);
            handler.count++;
            printf("Loaded: %s (Total bags: %d)\n", bag, handler.count);
        }

        pthread_mutex_unlock(&handler.mutex);
        sem_post(&handler.semFull);
        
        sleep(1); // Simulate delay in bag loading
    }
    return NULL;
}

void* unloadBags(void* arg) {
    for (int i = 0; i < 15; i++) {
        sem_wait(&handler.semFull);
        pthread_mutex_lock(&handler.mutex);
        
        if (handler.count > 0) {
            handler.count--;
            printf("Unloaded: %s (Total bags: %d)\n", handler.bags[handler.count], handler.count);
        }

        pthread_mutex_unlock(&handler.mutex);
        sem_post(&handler.semEmpty);
        
        sleep(2); // Simulate delay in bag unloading
    }
    return NULL;
}

int main() {
    handler.count = 0;
    sem_init(&handler.semEmpty, 0, MAX_BAGS);
    sem_init(&handler.semFull, 0, 0);
    pthread_mutex_init(&handler.mutex, NULL);

    pthread_t loaderThread, unloaderThread;

    pthread_create(&loaderThread, NULL, loadBags, NULL);
    pthread_create(&unloaderThread, NULL, unloadBags, NULL);

    pthread_join(loaderThread, NULL);
    pthread_join(unloaderThread, NULL);

    // Cleanup
    pthread_mutex_destroy(&handler.mutex);
    sem_destroy(&handler.semEmpty);
    sem_destroy(&handler.semFull);

    printf("Baggage handling simulation complete.\n");
    return 0;
}