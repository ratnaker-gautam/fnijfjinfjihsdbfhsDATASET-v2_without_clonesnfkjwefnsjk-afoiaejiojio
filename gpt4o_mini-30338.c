//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 100
#define MAX_BAGGAGE_LENGTH 50

typedef struct {
    char bagID[MAX_BAGGAGE_LENGTH];
    int weight;
    int processed; // 0 for not processed, 1 for processed
} Baggage;

Baggage baggageArray[MAX_BAGS];
int bagCount = 0;
pthread_mutex_t mutex;

void* handleBaggage(void* arg) {
    int index = *(int*)arg;
    free(arg); // Free allocated memory for index

    // Simulate baggage processing time
    usleep(rand() % 1000000);

    pthread_mutex_lock(&mutex);
    baggageArray[index].processed = 1; // Mark the baggage as processed
    printf("Processed baggage: %s, Weight: %dkg\n", baggageArray[index].bagID, baggageArray[index].weight);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void addBaggage(const char* id, int weight) {
    pthread_mutex_lock(&mutex);
    if (bagCount < MAX_BAGS) {
        strncpy(baggageArray[bagCount].bagID, id, MAX_BAGGAGE_LENGTH);
        baggageArray[bagCount].weight = weight;
        baggageArray[bagCount].processed = 0;
        bagCount++;
    } else {
        printf("Baggage system full! Cannot add more baggage.\n");
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&mutex, NULL);
    pthread_t threads[MAX_BAGS];

    // Simulating adding baggage
    addBaggage("Bag001", 20);
    addBaggage("Bag002", 25);
    addBaggage("Bag003", 15);
    addBaggage("Bag004", 30);
    addBaggage("Bag005", 22);

    // Creating threads for baggage handling
    for (int i = 0; i < bagCount; i++) {
        int *index = malloc(sizeof(int)); // Allocate memory for thread index
        *index = i; // Assign index

        if (pthread_create(&threads[i], NULL, handleBaggage, index) != 0) {
            fprintf(stderr, "Error creating thread for baggage %s\n", baggageArray[i].bagID);
            free(index); // Free allocated memory in case of error
            return EXIT_FAILURE;
        }
    }

    // Joining threads
    for (int i = 0; i < bagCount; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return EXIT_SUCCESS;
}