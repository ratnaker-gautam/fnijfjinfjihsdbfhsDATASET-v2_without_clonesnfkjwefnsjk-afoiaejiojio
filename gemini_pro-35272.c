//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Condition variable to signal when a room is available
pthread_cond_t room_available;

// Maximum number of guests that can be in the hotel
#define MAX_GUESTS 10

// Number of guests currently in the hotel
int num_guests = 0;

// Function to simulate a guest arriving at the hotel
void *guest_arrive(void *arg) {
    int guest_id = (int) arg;

    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there is a room available
    while (num_guests >= MAX_GUESTS) {
        pthread_cond_wait(&room_available, &mutex);
    }

    // Increment the number of guests
    num_guests++;

    // Release the mutex
    pthread_mutex_unlock(&mutex);

    // Simulate the guest staying in the hotel for a random amount of time
    sleep(rand() % 10 + 1);

    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Decrement the number of guests
    num_guests--;

    // Signal that a room is available
    pthread_cond_signal(&room_available);

    // Release the mutex
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&room_available, NULL);

    // Create a thread for each guest
    pthread_t guest_threads[MAX_GUESTS];
    for (int i = 0; i < MAX_GUESTS; i++) {
        pthread_create(&guest_threads[i], NULL, guest_arrive, (void *) i);
    }

    // Join all the guest threads
    for (int i = 0; i < MAX_GUESTS; i++) {
        pthread_join(guest_threads[i], NULL);
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&room_available);

    return 0;
}