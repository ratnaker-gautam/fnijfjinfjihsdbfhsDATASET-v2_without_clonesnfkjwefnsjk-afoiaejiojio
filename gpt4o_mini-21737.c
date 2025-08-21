//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define NUM_GUESTS 5
#define MAX_SEATS 3

sem_t available_seats;
pthread_mutex_t mutex;

void* guest(void* id) {
    int guest_id = *((int*)id);
    
    printf("Guest %d is arriving at the restaurant...\n", guest_id);
    
    // Wait for an available seat
    sem_wait(&available_seats);
    
    // Entering critical section to simulate getting seated
    pthread_mutex_lock(&mutex);
    
    printf("Guest %d has been seated!\n", guest_id);

    // Simulating dining time
    int dining_time = rand() % 5 + 1; // Dining for 1 to 5 seconds
    printf("Guest %d is dining for %d seconds.\n", guest_id, dining_time);
    sleep(dining_time);
    
    printf("Guest %d is done dining and leaving the restaurant.\n", guest_id);
    
    pthread_mutex_unlock(&mutex);
    
    // Signal that a seat has become available
    sem_post(&available_seats);
    
    return NULL;
}

int main() {
    pthread_t guests[NUM_GUESTS];
    int guest_ids[NUM_GUESTS];
    
    // Initialize semaphore and mutex
    sem_init(&available_seats, 0, MAX_SEATS);
    pthread_mutex_init(&mutex, NULL);
    
    // Create guest threads
    for (int i = 0; i < NUM_GUESTS; i++) {
        guest_ids[i] = i + 1; // Guest IDs start from 1
        if (pthread_create(&guests[i], NULL, guest, &guest_ids[i])) {
            fprintf(stderr, "Error creating thread for guest %d\n", guest_ids[i]);
            return 1;
        }
    }

    // Wait for all guests to finish
    for (int i = 0; i < NUM_GUESTS; i++) {
        pthread_join(guests[i], NULL);
    }
    
    // Clean up
    pthread_mutex_destroy(&mutex);
    sem_destroy(&available_seats);
    
    printf("All guests have dined and left the restaurant!\n");
    
    return 0;
}