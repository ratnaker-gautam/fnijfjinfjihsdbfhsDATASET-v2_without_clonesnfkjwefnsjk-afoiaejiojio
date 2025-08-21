//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define R 6371.01 // radius of the earth in km
#define d2r (PI/180.0) // convert degrees to radians
#define r2d (180.0/PI) // convert radians to degrees

// structure to hold GPS coordinates
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// function to calculate distance between two GPS coordinates
double calculateDistance(GPSCoordinate gps1, GPSCoordinate gps2) {
    double lat1 = gps1.latitude * d2r;
    double lat2 = gps2.latitude * d2r;
    double dLat = lat2 - lat1;
    double dLon = (gps2.longitude - gps1.longitude) * d2r;
    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1) * cos(lat2) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double distance = R * c; // distance in km
    return distance;
}

// function to convert GPS coordinates from degrees to radians
void convertToRadians(GPSCoordinate* gps) {
    gps->latitude *= d2r;
    gps->longitude *= d2r;
}

// function to convert GPS coordinates from radians to degrees
void convertToDegrees(GPSCoordinate* gps) {
    gps->latitude *= r2d;
    gps->longitude *= r2d;
}

// main function
int main() {
    // initialize GPS coordinates
    GPSCoordinate gps1, gps2;
    gps1.latitude = 37.774929; // San Francisco
    gps1.longitude = -122.419416;
    gps2.latitude = 40.712776; // New York City
    gps2.longitude = -74.005974;

    // convert GPS coordinates to radians
    convertToRadians(&gps1);
    convertToRadians(&gps2);

    // calculate distance between GPS coordinates
    double distance = calculateDistance(gps1, gps2);

    // print results
    printf("Distance between San Francisco and New York City: %.2f km\n", distance);

    return 0;
}