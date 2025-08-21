//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

// Initialize the GPS data
GPSData gpsData = {
    .latitude = 37.7749,
    .longitude = -122.4194,
    .altitude = 100,
    .speed = 0,
    .heading = 0
};

// Define the simulation parameters
#define SIMULATION_DURATION 1000 // seconds
#define UPDATE_INTERVAL 1 // seconds

// Simulate the GPS data
void simulateGPS() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the GPS data for the specified duration
    for (int i = 0; i < SIMULATION_DURATION; i += UPDATE_INTERVAL) {
        // Update the GPS data
        gpsData.latitude += (rand() % 100) / 10000.0;
        gpsData.longitude += (rand() % 100) / 10000.0;
        gpsData.altitude += (rand() % 10) / 100.0;
        gpsData.speed += (rand() % 10) / 100.0;
        gpsData.heading += (rand() % 10) / 100.0;

        // Print the GPS data to the console
        printf("Latitude: %f\n", gpsData.latitude);
        printf("Longitude: %f\n", gpsData.longitude);
        printf("Altitude: %f\n", gpsData.altitude);
        printf("Speed: %f\n", gpsData.speed);
        printf("Heading: %f\n\n", gpsData.heading);
    }
}

// Main function
int main() {
    // Simulate the GPS data
    simulateGPS();

    return 0;
}