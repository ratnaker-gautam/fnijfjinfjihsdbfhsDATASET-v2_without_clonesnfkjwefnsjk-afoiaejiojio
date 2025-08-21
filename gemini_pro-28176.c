//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the coordinate system
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Coordinate;

// Define the GPS data structure
typedef struct {
    Coordinate position;
    double speed;
    double heading;
} GPSData;

// Create a GPS data structure
GPSData gpsData;

// Initialize the GPS data
void initGPSData() {
    gpsData.position.latitude = 0.0;
    gpsData.position.longitude = 0.0;
    gpsData.position.altitude = 0.0;
    gpsData.speed = 0.0;
    gpsData.heading = 0.0;
}

// Update the GPS data
void updateGPSData() {
    // Simulate movement by updating the position and speed
    gpsData.position.latitude += 0.001;
    gpsData.position.longitude += 0.001;
    gpsData.speed = 10.0;
    gpsData.heading = 45.0;
}

// Display the GPS data
void displayGPSData() {
    printf("Latitude: %.6f\n", gpsData.position.latitude);
    printf("Longitude: %.6f\n", gpsData.position.longitude);
    printf("Altitude: %.2f\n", gpsData.position.altitude);
    printf("Speed: %.2f m/s\n", gpsData.speed);
    printf("Heading: %.2f degrees\n", gpsData.heading);
}

// Main function
int main() {
    // Initialize the GPS data
    initGPSData();

    // Simulate GPS data for 10 seconds
    for (int i = 0; i < 10; i++) {
        // Update the GPS data
        updateGPSData();

        // Display the GPS data
        displayGPSData();

        // Wait for 1 second
        sleep(1);
    }

    return 0;
}