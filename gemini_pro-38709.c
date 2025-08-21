//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location currentLocation;
    Location destination;
} GPSData;

void initGPSData(GPSData *gpsData, double latitude, double longitude) {
    gpsData->currentLocation.latitude = latitude;
    gpsData->currentLocation.longitude = longitude;
    gpsData->destination.latitude = 0;
    gpsData->destination.longitude = 0;
}

void setDestination(GPSData *gpsData, double latitude, double longitude) {
    gpsData->destination.latitude = latitude;
    gpsData->destination.longitude = longitude;
}

void simulateGPS(GPSData *gpsData) {
    if (gpsData->currentLocation.latitude == gpsData->destination.latitude && gpsData->currentLocation.longitude == gpsData->destination.longitude) {
        printf("You have reached your destination.\n");
        return;
    }

    // Calculate the distance between the current location and the destination.
    double dx = gpsData->destination.longitude - gpsData->currentLocation.longitude;
    double dy = gpsData->destination.latitude - gpsData->currentLocation.latitude;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the bearing from the current location to the destination.
    double bearing = atan2(dy, dx);

    // Move the current location towards the destination by a random distance.
    double speed = 50; // km/h
    double time = 1; // hour
    double distanceMoved = speed * time;
    double latitudeChange = distanceMoved * sin(bearing);
    double longitudeChange = distanceMoved * cos(bearing);
    gpsData->currentLocation.latitude += latitudeChange;
    gpsData->currentLocation.longitude += longitudeChange;

    // Print the current location and the distance to the destination.
    printf("Current location: (%f, %f)\n", gpsData->currentLocation.latitude, gpsData->currentLocation.longitude);
    printf("Distance to destination: %f km\n", distance);
}

int main() {
    // Initialize the GPS data.
    GPSData gpsData;
    initGPSData(&gpsData, 37.7749, -122.4194);

    // Set the destination.
    setDestination(&gpsData, 37.8043, -122.2528);

    // Simulate the GPS.
    while (1) {
        simulateGPS(&gpsData);
    }

    return 0;
}