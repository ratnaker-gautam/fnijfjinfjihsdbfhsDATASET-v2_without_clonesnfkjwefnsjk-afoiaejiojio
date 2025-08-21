//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOCATION_LEN 50
#define MAX_DESTINATIONS 5

typedef struct {
    char name[MAX_LOCATION_LEN];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location destinations[MAX_DESTINATIONS];
    int count;
} GPSData;

GPSData gpsData;

pthread_mutex_t lock;

void* user_input_thread(void* arg) {
    while (1) {
        char input[MAX_LOCATION_LEN];
        printf("Enter a destination (or type 'exit' to stop): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;  // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        pthread_mutex_lock(&lock);
        
        if (gpsData.count < MAX_DESTINATIONS) {
            snprintf(gpsData.destinations[gpsData.count].name, MAX_LOCATION_LEN, "%s", input);
            // Simulate some GPS coordinates for this example
            gpsData.destinations[gpsData.count].latitude = (rand() % 180) - 90; // Latitude between -90 and 90
            gpsData.destinations[gpsData.count].longitude = (rand() % 360) - 180; // Longitude between -180 and 180
            gpsData.count++;
            printf("Destination '%s' added.\n", input);
        } else {
            printf("Maximum destinations reached. Please clear some before adding new ones.\n");
        }
        
        pthread_mutex_unlock(&lock);
    }
    
    return NULL;
}

void* gps_navigation_thread(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        
        if (gpsData.count > 0) {
            for (int i = 0; i < gpsData.count; i++) {
                printf("Navigating to %s (Lat: %.2f, Long: %.2f)\n",
                       gpsData.destinations[i].name,
                       gpsData.destinations[i].latitude,
                       gpsData.destinations[i].longitude);
                sleep(2); // Simulates time taken to navigate to this location
            }
            gpsData.count = 0; // Clear destinations after navigating
            printf("All destinations have been navigated. Please enter new destinations.\n");
        }

        pthread_mutex_unlock(&lock);
        sleep(5); // Wait before checking for new destinations again
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    gpsData.count = 0;
    pthread_mutex_init(&lock, NULL);
    
    pthread_t input_thread, navigation_thread;
    pthread_create(&input_thread, NULL, user_input_thread, NULL);
    pthread_create(&navigation_thread, NULL, gps_navigation_thread, NULL);
    
    pthread_join(input_thread, NULL);
    
    // Cleanup the navigation thread
    printf("Shutting down GPS Navigation. Finalizing...\n");
    pthread_cancel(navigation_thread);
    pthread_join(navigation_thread, NULL);
    
    pthread_mutex_destroy(&lock);
    
    printf("GPS Navigation System stopped.\n");
    return 0;
}