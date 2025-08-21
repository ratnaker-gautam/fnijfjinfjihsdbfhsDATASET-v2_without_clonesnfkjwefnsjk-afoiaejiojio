//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    time_t timestamp;
} GPSData;

// Define the GPS simulator function
GPSData simulateGPS(double latitude, double longitude, double altitude, time_t timestamp) {
    // Create a new GPS data structure
    GPSData data;

    // Set the GPS data
    data.latitude = latitude;
    data.longitude = longitude;
    data.altitude = altitude;
    data.timestamp = timestamp;

    // Return the GPS data
    return data;
}

// Define the main function
int main() {
    // Create a GPS simulator
    GPSData gpsData;

    // Set the initial GPS data
    gpsData.latitude = 37.7749;
    gpsData.longitude = -122.4194;
    gpsData.altitude = 100;
    gpsData.timestamp = time(NULL);

    // Simulate GPS movement
    while (1) {
        // Update the GPS data
        gpsData = simulateGPS(gpsData.latitude, gpsData.longitude, gpsData.altitude, time(NULL));

        // Print the GPS data
        printf("Latitude: %f\n", gpsData.latitude);
        printf("Longitude: %f\n", gpsData.longitude);
        printf("Altitude: %f\n", gpsData.altitude);
        printf("Timestamp: %s\n", ctime(&gpsData.timestamp));

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}