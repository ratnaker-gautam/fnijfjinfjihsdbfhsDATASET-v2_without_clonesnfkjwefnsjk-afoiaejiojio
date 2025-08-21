//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

// Define the GPS simulator function
void GPS_Simulator(GPSData *gpsData) {
    // Update the GPS data based on the current position and speed
    gpsData->latitude += gpsData->speed * sin(gpsData->heading * M_PI / 180) * 0.01;
    gpsData->longitude += gpsData->speed * cos(gpsData->heading * M_PI / 180) * 0.01;
    gpsData->altitude += gpsData->speed * sin(gpsData->heading * M_PI / 180) * 0.01;
}

// Main function
int main() {
    // Initialize the GPS data
    GPSData gpsData = {
        .latitude = 0.0,
        .longitude = 0.0,
        .altitude = 0.0,
        .speed = 0.0,
        .heading = 0.0
    };

    // Start the GPS simulator
    while (1) {
        // Update the GPS data
        GPS_Simulator(&gpsData);

        // Print the GPS data
        printf("Latitude: %f\n", gpsData.latitude);
        printf("Longitude: %f\n", gpsData.longitude);
        printf("Altitude: %f\n", gpsData.altitude);
        printf("Speed: %f\n", gpsData.speed);
        printf("Heading: %f\n", gpsData.heading);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}