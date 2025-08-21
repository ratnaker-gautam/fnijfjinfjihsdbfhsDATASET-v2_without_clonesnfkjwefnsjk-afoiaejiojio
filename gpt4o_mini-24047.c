//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#define MAX_BUFFER 1024
#define NUM_LOCATIONS 5

// Struct to represent a GPS location
typedef struct {
    char locationName[MAX_BUFFER];
    double latitude;
    double longitude;
} Location;

// Simulated locations
Location locations[NUM_LOCATIONS] = {
    {"Home", 37.7749, -122.4194},
    {"Office", 37.7749, -122.4197},
    {"Mall", 37.7745, -122.4205},
    {"Park", 37.7750, -122.4210},
    {"Airport", 37.7740, -122.4260}
};

volatile int currentLocationIndex = 0;
pthread_mutex_t lock;

// Function to simulate GPS updating location
void* updateLocation(void* arg) {
    while (1) {
        sleep(3); // Update location every 3 seconds
        pthread_mutex_lock(&lock);
        currentLocationIndex = (currentLocationIndex + 1) % NUM_LOCATIONS;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// Function to simulate the UI
void* displayUI(void* arg) {
    while (1) {
        sleep(1); // Update display every 1 second
        pthread_mutex_lock(&lock);
        Location currentLocation = locations[currentLocationIndex];
        pthread_mutex_unlock(&lock);
        printf("Current Location: %s (Lat: %.4f, Lon: %.4f)\n",
               currentLocation.locationName,
               currentLocation.latitude,
               currentLocation.longitude);
    }
    return NULL;
}

// Function to handle GPS navigation command
void handleCommands() {
    char command[MAX_BUFFER];
    while (1) {
        printf("Enter a command (help, exit): ");
        fgets(command, MAX_BUFFER, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "help") == 0) {
            printf("Available commands:\n");
            printf("- help: Show this help message\n");
            printf("- exit: Exit the simulation\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting GPS simulation...\n");
            exit(0);
        } else {
            printf("Unknown command. Type 'help' for the list of commands.\n");
        }
    }
}

int main() {
    pthread_t gpsThread, uiThread;

    // Initialize the mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        fprintf(stderr, "Mutex initialization failed\n");
        return 1;
    }

    // Create threads for updating location and displaying UI
    pthread_create(&gpsThread, NULL, updateLocation, NULL);
    pthread_create(&uiThread, NULL, displayUI, NULL);

    // Handle user commands in the main thread
    handleCommands();

    // Cleanup and exit (will never reach here in normal operation)
    pthread_join(gpsThread, NULL);
    pthread_join(uiThread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}