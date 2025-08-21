//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <semaphore.h>

#define NUM_HACKERS 5
#define MAX_CONNECTIONS 3

typedef struct {
    int id;
    int connections;
    sem_t *sem;
} Hacker;

void *hacker_task(void *arg) {
    Hacker *hacker = (Hacker *)arg;

    while (1) {
        sem_wait(hacker->sem);

        // Simulate connection attempt
        printf("Hacker %d is trying to access the network...\n", hacker->id);
        int success = rand() % 2;  // Random success or failure (50% chance)
        usleep(rand() % 1000000); // Simulate some network activity time

        if (success) {
            hacker->connections++;
            printf("Hacker %d has successfully hacked a connection! Total connections: %d\n", hacker->id, hacker->connections);
        } else {
            printf("Hacker %d failed to hack a connection.\n", hacker->id);
        }

        sem_post(hacker->sem);
        sleep(rand() % 3); // Wait before trying again
    }

    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    // Create a semaphore to limit the number of concurrent connections
    sem_t sem;
    sem_init(&sem, 0, MAX_CONNECTIONS);

    pthread_t hackers[NUM_HACKERS];
    Hacker hacker_data[NUM_HACKERS];

    // Initialize and create hacker threads
    for (int i = 0; i < NUM_HACKERS; i++) {
        hacker_data[i].id = i + 1; // Hacker IDs are 1-based
        hacker_data[i].connections = 0; // Initial connections
        hacker_data[i].sem = &sem;

        if (pthread_create(&hackers[i], NULL, hacker_task, &hacker_data[i]) != 0) {
            fprintf(stderr, "Error creating thread for hacker %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    // Run for a limited time, then clean up
    sleep(10);

    // Cancel hacker threads and clean up
    for (int i = 0; i < NUM_HACKERS; i++) {
        pthread_cancel(hackers[i]);
        pthread_join(hackers[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&sem);
    
    printf("Cybernetic world has been hacked! Total connections made:\n");
    for (int i = 0; i < NUM_HACKERS; i++) {
        printf("Hacker %d made %d connections.\n", hacker_data[i].id, hacker_data[i].connections);
    }

    return 0;
}