//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Location;

typedef struct {
    Location currentLocation;
    double speed;
    double heading;
} GPSData;

GPSData getGPSData() {
    GPSData data;

    // Get the current location from the GPS receiver.
    data.currentLocation.latitude = 37.422408;
    data.currentLocation.longitude = -122.084067;
    data.currentLocation.altitude = 100.0;

    // Get the current speed from the GPS receiver.
    data.speed = 60.0; // km/h

    // Get the current heading from the GPS receiver.
    data.heading = 90.0; // degrees

    return data;
}

void printGPSData(GPSData data) {
    printf("Current Location:\n");
    printf("Latitude: %.6f\n", data.currentLocation.latitude);
    printf("Longitude: %.6f\n", data.currentLocation.longitude);
    printf("Altitude: %.2f m\n", data.currentLocation.altitude);
    printf("Speed: %.2f km/h\n", data.speed);
    printf("Heading: %.2f degrees\n", data.heading);
}

int main() {
    // Get the GPS data from the receiver.
    GPSData data = getGPSData();

    // Print the GPS data to the console.
    printGPSData(data);

    return 0;
}