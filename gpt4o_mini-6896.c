//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>
#include <string.h>

#define MAX_BAGS 10      // Maximum Bags in the system
#define NUM_CONVEYORS 3  // Number of conveyor belts

typedef struct {
    int id;
    char name[20];
} Baggage;

Baggage baggageQueue[MAX_BAGS];
int baggageCount = 0;

sem_t baggageSem;  // Semaphore for synchronizing baggage processing
pthread_mutex_t queueMutex; // Mutex for accessing the baggage queue

void* conveyorBelt(void* arg);
void* baggageHandler(void* arg);
void addBaggage(Baggage *baggage);
void printQueue();

int main() {
    pthread_t conveyors[NUM_CONVEYORS];
    pthread_t handler;

    // Initialize the semaphore and mutex
    sem_init(&baggageSem, 0, 0);
    pthread_mutex_init(&queueMutex, NULL);

    // Creating baggage handler thread
    pthread_create(&handler, NULL, baggageHandler, NULL);

    // Creating conveyor belt threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&conveyors[i], NULL, conveyorBelt, (void*)(long)i);
    }

    // Join threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
    }
    pthread_join(handler, NULL);

    // Cleanup
    sem_destroy(&baggageSem);
    pthread_mutex_destroy(&queueMutex);

    return 0;
}

void* conveyorBelt(void* arg) {
    long beltID = (long)arg;
    char* types[] = {"Suitcase", "Backpack", "Grocery Bag", "Laptop Bag", "Travel Bag"};

    while (1) {
        Baggage newBaggage;
        newBaggage.id = rand() % 1000; // Random ID for baggage
        strcpy(newBaggage.name, types[rand() % 5]); // Random baggage type

        addBaggage(&newBaggage);
        printf("Conveyor %ld processed: %s (ID: %d)\n", beltID, newBaggage.name, newBaggage.id);
        sleep(rand() % 3 + 1); // Sleep for a random time
    }
    return NULL;
}

void* baggageHandler(void* arg) {
    while (1) {
        sem_wait(&baggageSem); // Wait for baggage to process
        
        pthread_mutex_lock(&queueMutex);
        if (baggageCount > 0) {
            Baggage processedBaggage = baggageQueue[--baggageCount];
            printf("Baggage Handler processed: %s (ID: %d)\n", processedBaggage.name, processedBaggage.id);
            printQueue();
        }
        pthread_mutex_unlock(&queueMutex);
        
        sleep(1); // Sleep for a while
    }
    return NULL;
}

void addBaggage(Baggage *baggage) {
    pthread_mutex_lock(&queueMutex);
    if (baggageCount < MAX_BAGS) {
        baggageQueue[baggageCount++] = *baggage;
        sem_post(&baggageSem); // Signal that there's baggage to process
    } else {
        printf("Baggage queue full! Unable to add %s (ID: %d)\n", baggage->name, baggage->id);
    }
    pthread_mutex_unlock(&queueMutex);
}

void printQueue() {
    printf("Current baggage in queue:\n");
    for (int i = 0; i < baggageCount; i++) {
        printf("  [%d] %s (ID: %d)\n", i, baggageQueue[i].name, baggageQueue[i].id);
    }
    printf("\n");
}