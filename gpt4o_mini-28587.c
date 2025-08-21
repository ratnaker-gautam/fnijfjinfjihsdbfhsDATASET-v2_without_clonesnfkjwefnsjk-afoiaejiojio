//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGGAGE 50

typedef struct {
    int id;
    char owner[30];
    int isLoaded;
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int baggageCount = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void loadBaggage(int id, const char* owner) {
    pthread_mutex_lock(&mutex);
    if (baggageCount < MAX_BAGGAGE) {
        baggageQueue[baggageCount].id = id;
        strcpy(baggageQueue[baggageCount].owner, owner);
        baggageQueue[baggageCount].isLoaded = 1;
        printf("Loaded baggage ID: %d, Owner: %s\n", id, owner);
        baggageCount++;
    } else {
        printf("Baggage loading failed: Queue is full!\n");
    }
    pthread_mutex_unlock(&mutex);
}

void unloadBaggage(int id) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < baggageCount; i++) {
        if (baggageQueue[i].id == id && baggageQueue[i].isLoaded) {
            baggageQueue[i].isLoaded = 0; // Mark as unloaded
            printf("Unloaded baggage ID: %d, Owner: %s\n", id, baggageQueue[i].owner);
            return;
        }
    }
    printf("Baggage ID: %d not found or already unloaded!\n", id);
    pthread_mutex_unlock(&mutex);
}

void displayBaggageStatus() {
    pthread_mutex_lock(&mutex);
    printf("\n--- Baggage Status ---\n");
    for (int i = 0; i < baggageCount; i++) {
        printf("ID: %d, Owner: %s, Status: %s\n", 
               baggageQueue[i].id, 
               baggageQueue[i].owner, 
               baggageQueue[i].isLoaded ? "Loaded" : "Unloaded");
    }
    printf("-----------------------\n");
    pthread_mutex_unlock(&mutex);
}

void* baggageLoader(void* arg) {
    for (int i = 0; i < 5; i++) {
        char owner[30];
        sprintf(owner, "Owner%d", i + 1);
        loadBaggage(i + 1, owner);
        sleep(rand() % 2); // Simulate loading time
    }
    return NULL;
}

void* baggageUnloader(void* arg) {
    for (int i = 0; i < 5; i++) {
        unloadBaggage(i + 1);
        sleep(rand() % 3); // Simulate unloading time
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t loaderThread, unloaderThread;

    // Create threads for loading and unloading
    pthread_create(&loaderThread, NULL, baggageLoader, NULL);
    pthread_create(&unloaderThread, NULL, baggageUnloader, NULL);

    // Wait for both threads to finish
    pthread_join(loaderThread, NULL);
    pthread_join(unloaderThread, NULL);

    // Display final baggage status
    displayBaggageStatus();

    return 0;
}