//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
// GPS Navigation Simulation in C using Multithreading

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Global variables
int current_location_x = 0;
int current_location_y = 0;
int destination_location_x = 100;
int destination_location_y = 100;
pthread_mutex_t lock;

// Function to simulate GPS receiver
void *gps_receiver(void *args) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&lock);

        // Update the current location
        current_location_x += rand() % 10;
        current_location_y += rand() % 10;

        // Unlock the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Function to simulate navigation system
void *navigation_system(void *args) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&lock);

        // Calculate the distance to the destination
        int distance_x = destination_location_x - current_location_x;
        int distance_y = destination_location_y - current_location_y;
        int distance = sqrt(distance_x * distance_x + distance_y * distance_y);

        // Print the distance to the destination
        printf("Distance to destination: %d\n", distance);

        // Unlock the mutex
        pthread_mutex_unlock(&lock);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

int main() {
    // Initialize the mutex
    pthread_mutex_init(&lock, NULL);

    // Create the GPS receiver thread
    pthread_t gps_receiver_thread;
    pthread_create(&gps_receiver_thread, NULL, gps_receiver, NULL);

    // Create the navigation system thread
    pthread_t navigation_system_thread;
    pthread_create(&navigation_system_thread, NULL, navigation_system, NULL);

    // Join the threads
    pthread_join(gps_receiver_thread, NULL);
    pthread_join(navigation_system_thread, NULL);

    // Destroy the mutex
    pthread_mutex_destroy(&lock);

    return 0;
}