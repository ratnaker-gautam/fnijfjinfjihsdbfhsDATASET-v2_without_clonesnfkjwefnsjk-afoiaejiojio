//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENTS 1000 // Maximum number of events to log
#define EVENT_SIZE 64 // Maximum size of an event message

// Struct to hold event data
typedef struct {
    char message[EVENT_SIZE]; // Event message
    time_t timestamp; // Timestamp of the event
} Event;

// Global variables
int eventCount = 0; // Number of events logged
Event events[MAX_EVENTS]; // Array to hold events
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER; // Mutex for thread safety

// Function to log an event
void logEvent(const char* message) {
    pthread_mutex_lock(&mutex); // Lock mutex for thread safety
    if (eventCount >= MAX_EVENTS) {
        printf("Event log is full.\n");
        pthread_mutex_unlock(&mutex);
        return;
    }
    strncpy(events[eventCount].message, message, EVENT_SIZE); // Copy message to event struct (limited to EVENT_SIZE)
    events[eventCount].timestamp = time(NULL); // Get current timestamp for the event
    eventCount++; // Increment event count
    pthread_mutex_unlock(&mutex);
}

// Function to print all logged events
void printEvents() {
    pthread_mutex_lock(&mutex); // Lock mutex for thread safety
    printf("=== Event Log ===\n");
    for (int i = 0; i < eventCount; i++) {
        printf("%s - %ld\n", events[i].message, events[i].timestamp); // Print event message and timestamp
    }
    printf("=================\n");
    pthread_mutex_unlock(&mutex);
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Example usage
    logEvent("Program started.");
    int randomNumber = rand() % 100;
    char message[EVENT_SIZE];
    sprintf(message, "Random number: %d", randomNumber);
    logEvent(message);

    // Wait for user input before exiting
    printf("Press enter to exit...\n");
    getchar();

    return 0;
}