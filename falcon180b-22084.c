//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPSLocation;

typedef struct {
    double latitude;
    double longitude;
    double distance;
} GPSRoute;

GPSLocation getGPSLocation() {
    GPSLocation gps;
    gps.latitude = rand() % 180 - 90;
    gps.longitude = rand() % 360 - 180;
    gps.altitude = rand() % 1000;
    return gps;
}

GPSRoute getGPSRoute(GPSLocation start, GPSLocation end) {
    double dLat = end.latitude - start.latitude;
    double dLon = end.longitude - start.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(start.latitude) * cos(end.latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;
    GPSRoute route;
    route.latitude = start.latitude;
    route.longitude = start.longitude;
    route.distance = distance;
    return route;
}

int main() {
    srand(time(NULL));
    GPSLocation currentLocation = getGPSLocation();
    GPSLocation destination = getGPSLocation();
    GPSRoute route = getGPSRoute(currentLocation, destination);

    printf("Current location: %f, %f, %f\n", currentLocation.latitude, currentLocation.longitude, currentLocation.altitude);
    printf("Destination: %f, %f, %f\n", destination.latitude, destination.longitude, destination.altitude);
    printf("Route distance: %f\n", route.distance);

    return 0;
}