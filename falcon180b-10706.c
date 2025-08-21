//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Earth's radius in meters
#define EARTH_RADIUS 6371000.0

// GPS coordinates data structure
typedef struct {
    double latitude; // in degrees
    double longitude; // in degrees
} GPSCoordinate;

// Function to calculate distance between two GPS coordinates
double calculateDistance(GPSCoordinate* coordinate1, GPSCoordinate* coordinate2) {
    double dLat = coordinate2->latitude - coordinate1->latitude;
    double dLon = coordinate2->longitude - coordinate1->longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(coordinate1->latitude * PI / 180) * cos(coordinate2->latitude * PI / 180) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;
    return distance;
}

// Function to convert GPS coordinates from degrees to radians
void convertToRadians(GPSCoordinate* coordinate) {
    coordinate->latitude = coordinate->latitude * PI / 180.0;
    coordinate->longitude = coordinate->longitude * PI / 180.0;
}

// Main function
int main() {
    // Initialize GPS coordinates
    GPSCoordinate startCoordinate, endCoordinate;
    startCoordinate.latitude = 37.7749; // San Francisco
    startCoordinate.longitude = -122.4194;
    endCoordinate.latitude = 40.7128; // New York
    endCoordinate.longitude = -74.0060;

    // Convert GPS coordinates to radians
    convertToRadians(&startCoordinate);
    convertToRadians(&endCoordinate);

    // Calculate distance between GPS coordinates
    double distance = calculateDistance(&startCoordinate, &endCoordinate);

    // Print results
    printf("Distance between San Francisco and New York: %.2f km\n", distance);

    return 0;
}