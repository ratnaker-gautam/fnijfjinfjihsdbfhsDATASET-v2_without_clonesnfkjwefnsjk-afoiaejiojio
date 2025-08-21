//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define PI 3.14159265358979323846

// Global variables for GPS data
double latitude;
double longitude;
double altitude;

// Function prototypes
void *gps_simulator(void *arg);
void update_gps_data(double latitude, double longitude, double altitude);

// Main function
int main() {
    // Create a thread to simulate the GPS
    pthread_t gps_thread;
    pthread_create(&gps_thread, NULL, gps_simulator, NULL);

    // Main loop
    while (1) {
        // Update the GPS data
        update_gps_data(latitude, longitude, altitude);

        // Print the GPS data
        printf("Latitude: %.6f\n", latitude);
        printf("Longitude: %.6f\n", longitude);
        printf("Altitude: %.2f m\n", altitude);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}

// GPS simulator function
void *gps_simulator(void *arg) {
    // Local variables
    double start_latitude = 37.4275; // San Francisco, CA
    double start_longitude = -122.0841;
    double start_altitude = 0.0;
    double speed = 60.0; // km/h
    double heading = 0.0; // degrees

    // Loop forever
    while (1) {
        // Update the GPS data
        latitude = start_latitude + (speed / 3600.0) * cos(heading * PI / 180.0);
        longitude = start_longitude + (speed / 3600.0) * sin(heading * PI / 180.0);
        altitude = start_altitude;

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Function to update the GPS data
void update_gps_data(double latitude, double longitude, double altitude) {
    // Update the global GPS data variables
    latitude = latitude;
    longitude = longitude;
    altitude = altitude;
}