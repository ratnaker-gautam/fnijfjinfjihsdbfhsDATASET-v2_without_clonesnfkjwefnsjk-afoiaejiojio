//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

typedef struct {
    double latitude;
    double longitude;
} Location;

Location currentLocation;
Location destination;
double distance;
double bearing;

void initialize() {
    printf("Enter current location (latitude, longitude): ");
    scanf("%lf, %lf", &currentLocation.latitude, &currentLocation.longitude);
    printf("Enter destination (latitude, longitude): ");
    scanf("%lf, %lf", &destination.latitude, &destination.longitude);
    calculateDistance();
    calculateBearing();
}

void calculateDistance() {
    double dLat = destination.latitude - currentLocation.latitude;
    double dLon = destination.longitude - currentLocation.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(currentLocation.latitude) * cos(destination.latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = EARTH_RADIUS * c;
}

void calculateBearing() {
    double y = sin(destination.latitude - currentLocation.latitude) * cos(destination.longitude);
    double x = cos(currentLocation.latitude) * sin(destination.longitude) - sin(currentLocation.latitude) * cos(destination.latitude) * cos(destination.longitude - currentLocation.longitude);
    bearing = atan2(y, x);
    if (bearing < 0) {
        bearing += 2 * PI;
    }
}

void displayInformation() {
    printf("Current location: %.4lf N, %.4lf E\n", currentLocation.latitude, currentLocation.longitude);
    printf("Destination: %.4lf N, %.4lf E\n", destination.latitude, destination.longitude);
    printf("Distance: %.2lf km\n", distance);
    printf("Bearing: %.2lf degrees\n", bearing * 180 / PI);
}

int main() {
    initialize();
    displayInformation();
    return 0;
}