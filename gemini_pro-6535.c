//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>

// GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    double timestamp;
} gps_data_t;

// GPS simulator thread
void *gps_simulator(void *args) {
    gps_data_t *gps_data = (gps_data_t *)args;

    // Initial GPS data
    gps_data->latitude = 37.7833;
    gps_data->longitude = -122.4167;
    gps_data->altitude = 0.0;
    gps_data->speed = 0.0;
    gps_data->heading = 0.0;
    gps_data->timestamp = 0.0;

    // GPS simulation loop
    while (1) {
        // Update GPS data
        gps_data->latitude += 0.0001;
        gps_data->longitude += 0.0001;
        gps_data->altitude += 0.01;
        gps_data->speed += 0.1;
        gps_data->heading += 1.0;
        gps_data->timestamp += 1.0;

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Main function
int main() {
    // Create GPS data
    gps_data_t gps_data;

    // Create GPS simulator thread
    pthread_t gps_simulator_thread;
    pthread_create(&gps_simulator_thread, NULL, gps_simulator, (void *)&gps_data);

    // Main loop
    while (1) {
        // Print GPS data
        printf("Latitude: %f\n", gps_data.latitude);
        printf("Longitude: %f\n", gps_data.longitude);
        printf("Altitude: %f\n", gps_data.altitude);
        printf("Speed: %f\n", gps_data.speed);
        printf("Heading: %f\n", gps_data.heading);
        printf("Timestamp: %f\n\n", gps_data.timestamp);

        // Sleep for 1 second
        sleep(1);
    }

    // Join GPS simulator thread
    pthread_join(gps_simulator_thread, NULL);

    return 0;
}