//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define R 6371.0
#define DEG2RAD(x) (x * PI / 180.0)

// Define GPS coordinates
struct GPSCoordinate {
    double latitude;
    double longitude;
};

// Define GPS functions
void initGPS(struct GPSCoordinate *gps) {
    gps->latitude = rand() % 180 - 90;
    gps->longitude = rand() % 360 - 180;
}

void printGPS(struct GPSCoordinate gps) {
    printf("Latitude: %.2f\n", gps.latitude);
    printf("Longitude: %.2f\n", gps.longitude);
}

// Define GPS navigation functions
double calculateDistance(struct GPSCoordinate from, struct GPSCoordinate to) {
    double deltaLat = DEG2RAD(to.latitude - from.latitude);
    double deltaLon = DEG2RAD(to.longitude - from.longitude);
    double a = sin(deltaLat / 2) * sin(deltaLat / 2) + cos(DEG2RAD(from.latitude)) * cos(DEG2RAD(to.latitude)) * sin(deltaLon / 2) * sin(deltaLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = R * c;
    return distance;
}

void navigateGPS(struct GPSCoordinate *gps, struct GPSCoordinate destination) {
    double distance = calculateDistance(*gps, destination);
    printf("Distance to destination: %.2f km\n", distance);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    struct GPSCoordinate gps, destination;
    initGPS(&gps);
    initGPS(&destination);
    printGPS(gps);
    printGPS(destination);
    navigateGPS(&gps, destination);
    return 0;
}