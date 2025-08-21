//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

void initializeGPS(GPSData* gps) {
    gps->latitude = 0;
    gps->longitude = 0;
    gps->altitude = 0;
    gps->speed = 0;
    gps->heading = 0;
}

void updateGPS(GPSData* gps, double latitude, double longitude, double altitude, double speed, double heading) {
    gps->latitude = latitude;
    gps->longitude = longitude;
    gps->altitude = altitude;
    gps->speed = speed;
    gps->heading = heading;
}

void printGPS(GPSData* gps) {
    printf("Latitude: %.6f\n", gps->latitude);
    printf("Longitude: %.6f\n", gps->longitude);
    printf("Altitude: %.2f meters\n", gps->altitude);
    printf("Speed: %.2f km/h\n", gps->speed);
    printf("Heading: %.2f degrees\n", gps->heading);
}

int main() {
    GPSData gps;
    initializeGPS(&gps);

    double latitude = 37.7749;
    double longitude = -122.4194;
    double altitude = 0;
    double speed = 0;
    double heading = 0;

    updateGPS(&gps, latitude, longitude, altitude, speed, heading);
    printf("Current location:\n");
    printGPS(&gps);

    double distance = 1000;
    double bearing = 90;
    double newLatitude = latitude + distance * cos(bearing * M_PI / 180);
    double newLongitude = longitude + distance * sin(bearing * M_PI / 180);

    updateGPS(&gps, newLatitude, newLongitude, altitude, speed, heading);
    printf("\nAfter traveling %.2f meters north:\n", distance);
    printGPS(&gps);

    return 0;
}