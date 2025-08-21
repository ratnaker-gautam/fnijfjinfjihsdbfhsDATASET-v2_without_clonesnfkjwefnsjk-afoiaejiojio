//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>

#define MAX_DESTINATIONS 10
#define MAX_NAME_LENGTH 100
#define GPS_UPDATE_INTERVAL 2

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location destinations[MAX_DESTINATIONS];
    int destination_count;
    int current_destination_index;
    int is_navigating;
    pthread_mutex_t lock;
} GPSData;

GPSData gps_data;

void* gps_update(void* arg) {
    while (1) {
        sleep(GPS_UPDATE_INTERVAL);
        pthread_mutex_lock(&gps_data.lock);
        if (gps_data.is_navigating) {
            printf("\nNavigating to %s...\n", gps_data.destinations[gps_data.current_destination_index].name);
            // Simulate GPS updates
            printf("Current Latitude: %.6f, Current Longitude: %.6f\n", 
                    gps_data.destinations[gps_data.current_destination_index].latitude, 
                    gps_data.destinations[gps_data.current_destination_index].longitude);
            if (gps_data.current_destination_index < gps_data.destination_count - 1) {
                gps_data.current_destination_index++;
            } else {
                printf("Arrived at last destination: %s\n", gps_data.destinations[gps_data.current_destination_index].name);
                gps_data.is_navigating = 0; // Stop navigating
            }
        }
        pthread_mutex_unlock(&gps_data.lock);
    }
    return NULL;
}

void add_destination(const char* name, double latitude, double longitude) {
    pthread_mutex_lock(&gps_data.lock);
    if (gps_data.destination_count < MAX_DESTINATIONS) {
        strncpy(gps_data.destinations[gps_data.destination_count].name, name, MAX_NAME_LENGTH);
        gps_data.destinations[gps_data.destination_count].latitude = latitude;
        gps_data.destinations[gps_data.destination_count].longitude = longitude;
        gps_data.destination_count++;
        printf("Added destination: %s (%.6f, %.6f)\n", name, latitude, longitude);
    } else {
        printf("Cannot add more destinations.\n");
    }
    pthread_mutex_unlock(&gps_data.lock);
}

void start_navigation() {
    pthread_mutex_lock(&gps_data.lock);
    if (gps_data.destination_count > 0) {
        gps_data.is_navigating = 1;
        gps_data.current_destination_index = 0;
        printf("Starting navigation...\n");
    } else {
        printf("No destinations to navigate to.\n");
    }
    pthread_mutex_unlock(&gps_data.lock);
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nExiting GPS Navigation Simulation...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&gps_data.lock, NULL);
    gps_data.destination_count = 0;
    gps_data.current_destination_index = 0;
    gps_data.is_navigating = 0;

    pthread_t gps_thread;
    pthread_create(&gps_thread, NULL, gps_update, NULL);

    add_destination("Home", 37.7749, -122.4194); // San Francisco
    add_destination("Office", 34.0522, -118.2437); // Los Angeles
    add_destination("Beach", 36.7783, -119.4179); // California

    start_navigation();

    pthread_join(gps_thread, NULL);
    pthread_mutex_destroy(&gps_data.lock);
    return 0;
}