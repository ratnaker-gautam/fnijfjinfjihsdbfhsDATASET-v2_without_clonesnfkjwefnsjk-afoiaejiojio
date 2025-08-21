//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371

typedef struct {
    double latitude;
    double longitude;
} GPSLocation;

GPSLocation currentLocation;
GPSLocation destination;
double distance;
double bearing;

void initialize() {
    currentLocation.latitude = 37.774929;
    currentLocation.longitude = -122.419416;

    destination.latitude = 37.774929 + 0.1;
    destination.longitude = -122.419416 + 0.1;

    distance = 0.1;
    bearing = 0;
}

void calculateDistance() {
    distance = 2 * EARTH_RADIUS * atan2(sqrt(pow(sin((destination.latitude - currentLocation.latitude) / 2), 2) + cos(currentLocation.latitude) * cos(destination.latitude) * pow(sin((destination.longitude - currentLocation.longitude) / 2), 2)), sqrt(pow(sin((destination.latitude - currentLocation.latitude) / 2), 2) + cos(currentLocation.latitude) * cos(destination.latitude) * pow(sin((destination.longitude - currentLocation.longitude) / 2), 2)));
}

void calculateBearing() {
    double y = sin((destination.latitude - currentLocation.latitude) / 2) * cos(destination.latitude);
    double x = cos(currentLocation.latitude) * sin(destination.latitude) - sin(currentLocation.latitude) * cos(destination.latitude) * cos((destination.longitude - currentLocation.longitude) / 2);
    bearing = atan2(y, x);
}

void displayLocation() {
    printf("Current location: %lf, %lf\n", currentLocation.latitude, currentLocation.longitude);
    printf("Destination: %lf, %lf\n", destination.latitude, destination.longitude);
    printf("Distance: %.2lf km\n", distance);
    printf("Bearing: %.2lf degrees\n", bearing * 180 / PI);
}

int main() {
    initialize();
    calculateDistance();
    calculateBearing();
    displayLocation();

    return 0;
}