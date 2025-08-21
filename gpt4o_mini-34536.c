//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGGAGE 10
#define NUM_CONVEYORS 3

typedef struct {
    int id;
    char destination[50];
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int baggageCount = 0;
pthread_mutex_t lock;
pthread_cond_t baggageAdded;

void *conveyorBelt(void *arg) {
    int conveyorID = *(int *)arg;
    while (1) {
        pthread_mutex_lock(&lock);
        
        while (baggageCount == 0) {
            pthread_cond_wait(&baggageAdded, &lock);
        }
        
        Baggage bag = baggageQueue[0];
        for (int i = 1; i < baggageCount; i++) {
            baggageQueue[i - 1] = baggageQueue[i];
        }
        baggageCount--;
        
        printf("Conveyor %d is processing baggage %d destined for %s\n", conveyorID, bag.id, bag.destination);
        
        pthread_mutex_unlock(&lock);
        sleep(1); // Simulate time taken to process baggage
    }
    return NULL;
}

void addBaggage(int id, const char *destination) {
    pthread_mutex_lock(&lock);
    
    if (baggageCount < MAX_BAGGAGE) {
        baggageQueue[baggageCount].id = id;
        strncpy(baggageQueue[baggageCount].destination, destination, 49);
        baggageQueue[baggageCount].destination[49] = '\0'; // Null-terminate the string
        baggageCount++;
        
        printf("Baggage %d added, destined for %s\n", id, destination);
        pthread_cond_signal(&baggageAdded);
    } else {
        printf("Baggage area full. Unable to add baggage %d\n", id);
    }
    
    pthread_mutex_unlock(&lock);
}

void *baggageGenerator(void *arg) {
    int id = 1;
    char *destinations[] = {"New York", "Los Angeles", "Chicago", "Houston", "Miami"};
    int destCount = 5;
    
    while (1) {
        addBaggage(id++, destinations[rand() % destCount]);
        sleep(rand() % 3 + 1); // Random wait between adding baggage
    }
    return NULL;
}

int main() {
    pthread_t conveyors[NUM_CONVEYORS];
    pthread_t generatorThread;
    int conveyorIDs[NUM_CONVEYORS];

    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&baggageAdded, NULL);

    // Create conveyor threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorIDs[i] = i + 1;
        pthread_create(&conveyors[i], NULL, conveyorBelt, &conveyorIDs[i]);
    }

    // Create baggage generator thread
    pthread_create(&generatorThread, NULL, baggageGenerator, NULL);

    // Join threads (though in this example it never ends)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
    }
    pthread_join(generatorThread, NULL);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&baggageAdded);
    
    return 0;
}