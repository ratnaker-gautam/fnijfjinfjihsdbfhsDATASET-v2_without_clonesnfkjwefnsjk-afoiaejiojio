//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_BAGS 5
#define BAG_NAME_LENGTH 20

typedef struct {
    char name[BAG_NAME_LENGTH];
    int status; // 0 for checked-in, 1 for loaded
} Baggage;

Baggage baggageQueue[MAX_BAGS];
int front = -1, rear = -1;
sem_t empty, full;

void* baggageCheckIn(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&empty);
        // Simulate baggage check-in
        front = (front + 1) % MAX_BAGS;
        sprintf(baggageQueue[front].name, "Baggage_%d", i + 1);
        baggageQueue[front].status = 0; // checked-in
        printf("Checked-in: %s\n", baggageQueue[front].name);
        sem_post(&full);
        sleep(1); // sleep to simulate time taken for check-in
    }
    return NULL;
}

void* baggageLoading(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        sem_wait(&full);
        // Simulate baggage loading
        rear = (rear + 1) % MAX_BAGS;
        printf("Loading: %s\n", baggageQueue[rear].name);
        baggageQueue[rear].status = 1; // loaded
        sem_post(&empty);
        sleep(1); // sleep to simulate time taken for loading
    }
    return NULL;
}

int main() {
    pthread_t checkInThread, loadingThread;
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);

    // Create threads for baggage check-in and loading
    pthread_create(&checkInThread, NULL, baggageCheckIn, NULL);
    pthread_create(&loadingThread, NULL, baggageLoading, NULL);

    // Wait for threads to finish
    pthread_join(checkInThread, NULL);
    pthread_join(loadingThread, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);

    printf("All bags processed successfully!\n");
    return 0;
}