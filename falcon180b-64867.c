//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
} GPSCoord;

// Function to calculate the distance between two GPS coordinates
double calculateDistance(GPSCoord coord1, GPSCoord coord2) {
    double dLat = coord1.lat - coord2.lat;
    double dLon = coord1.lon - coord2.lon;
    double a = pow(sin(dLat/2), 2) + cos(coord1.lat) * cos(coord2.lat) * pow(sin(dLon/2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return 6371 * c; // Earth's radius in kilometers
}

// Function to calculate the bearing between two GPS coordinates
double calculateBearing(GPSCoord coord1, GPSCoord coord2) {
    double y = sin(coord2.lat - coord1.lat) * cos(coord2.lon);
    double x = cos(coord1.lat) * sin(coord2.lon) - sin(coord1.lat) * cos(coord2.lon) * cos(coord2.lat - coord1.lat);
    double bearing = atan2(y, x);
    return bearing;
}

// Function to calculate the final destination based on the current location and the destination location
GPSCoord calculateFinalDestination(GPSCoord currentLocation, GPSCoord destination, double distance) {
    GPSCoord finalDestination;
    double bearing = calculateBearing(currentLocation, destination);
    finalDestination.lat = currentLocation.lat + distance * sin(bearing);
    finalDestination.lon = currentLocation.lon + distance * cos(bearing);
    return finalDestination;
}

// Function to simulate GPS navigation
void simulateGPSNavigation(GPSCoord currentLocation, GPSCoord destination, double distance) {
    GPSCoord finalDestination = calculateFinalDestination(currentLocation, destination, distance);
    printf("Starting location: %.2f, %.2f\n", currentLocation.lat, currentLocation.lon);
    printf("Destination: %.2f, %.2f\n", destination.lat, destination.lon);
    printf("Distance: %.2f kilometers\n", distance);
    printf("Final destination: %.2f, %.2f\n", finalDestination.lat, finalDestination.lon);
}

int main() {
    GPSCoord currentLocation;
    currentLocation.lat = 37.774929;
    currentLocation.lon = -122.419416;
    GPSCoord destination;
    destination.lat = 40.712776;
    destination.lon = -74.005974;
    double distance = 4134.37; // Distance between San Francisco and New York City in kilometers
    simulateGPSNavigation(currentLocation, destination, distance);
    return 0;
}