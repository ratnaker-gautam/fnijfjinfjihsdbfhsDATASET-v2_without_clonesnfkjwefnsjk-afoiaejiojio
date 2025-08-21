//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

// GPS coordinates struct
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Function to calculate distance between two GPS coordinates
double calculateDistance(GPSCoordinate gps1, GPSCoordinate gps2) {
    double lat1 = gps1.latitude * PI / 180.0;
    double lat2 = gps2.latitude * PI / 180.0;
    double dLat = lat2 - lat1;
    double dLon = (gps2.longitude - gps1.longitude) * PI / 180.0;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Function to calculate bearing between two GPS coordinates
double calculateBearing(GPSCoordinate gps1, GPSCoordinate gps2) {
    double lat1 = gps1.latitude * PI / 180.0;
    double lat2 = gps2.latitude * PI / 180.0;
    double dLon = (gps2.longitude - gps1.longitude) * PI / 180.0;
    double y = sin(dLon) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dLon);
    double bearing = atan2(y, x);
    return bearing * 180.0 / PI;
}

int main() {
    // User's current GPS coordinates
    GPSCoordinate currentGPS = {37.774929, -122.419416};

    // Destination GPS coordinates
    GPSCoordinate destinationGPS = {40.712776, -74.005974};

    // Distance between current and destination GPS coordinates
    double distance = calculateDistance(currentGPS, destinationGPS);

    // Bearing between current and destination GPS coordinates
    double bearing = calculateBearing(currentGPS, destinationGPS);

    // Print GPS navigation instructions
    printf("GPS Navigation:\n");
    printf("Distance to destination: %.2f km\n", distance);
    printf("Bearing to destination: %.2f degrees\n", bearing);

    return 0;
}