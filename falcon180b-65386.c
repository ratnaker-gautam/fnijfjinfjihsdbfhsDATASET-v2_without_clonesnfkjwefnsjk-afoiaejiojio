//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359
#define EARTH_RADIUS 6371.0

struct GPSCoordinate {
    double latitude;
    double longitude;
};

struct GPSCoordinate getGPSCoordinate(double latitude, double longitude) {
    struct GPSCoordinate gpsCoordinate;
    gpsCoordinate.latitude = latitude;
    gpsCoordinate.longitude = longitude;
    return gpsCoordinate;
}

double calculateDistance(struct GPSCoordinate gps1, struct GPSCoordinate gps2) {
    double distance;
    double deltaLat = gps2.latitude - gps1.latitude;
    double deltaLon = gps2.longitude - gps1.longitude;
    distance = sqrt(pow(deltaLat, 2.0) + pow(deltaLon, 2.0)) * EARTH_RADIUS;
    return distance;
}

void printGPSCoordinate(struct GPSCoordinate gps) {
    printf("Latitude: %lf, Longitude: %lf\n", gps.latitude, gps.longitude);
}

int main() {
    struct GPSCoordinate currentLocation;
    struct GPSCoordinate destination;
    double distance;

    // Get current location from GPS
    currentLocation = getGPSCoordinate(37.7749, -122.4194);

    // Get destination from user input
    printf("Enter destination latitude and longitude (in degrees): ");
    scanf("%lf %lf", &destination.latitude, &destination.longitude);

    // Calculate distance between current location and destination
    distance = calculateDistance(currentLocation, destination);

    // Print results
    printf("Current location: ");
    printGPSCoordinate(currentLocation);
    printf("Destination: ");
    printGPSCoordinate(destination);
    printf("Distance between current location and destination: %lf km\n", distance);

    return 0;
}