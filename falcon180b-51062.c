//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.009

typedef struct {
    double lat;
    double lon;
} Location;

Location currentLocation;
Location destinationLocation;
double distance;
double bearing;

void init() {
    srand(time(NULL));
    currentLocation.lat = rand() % 90 + 1;
    currentLocation.lon = rand() % 180 + 1;
    destinationLocation.lat = rand() % 90 + 1;
    destinationLocation.lon = rand() % 180 + 1;
    distance = 0;
    bearing = 0;
}

void calculateBearing() {
    double dLat = destinationLocation.lat - currentLocation.lat;
    double dLon = destinationLocation.lon - currentLocation.lon;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(currentLocation.lat) * cos(destinationLocation.lat) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    bearing = (destinationLocation.lon - currentLocation.lon) > 0? (c > PI? c - 2 * PI : c) : (c < -PI? c + 2 * PI : c);
}

void calculateDistance() {
    double dLat = destinationLocation.lat - currentLocation.lat;
    double dLon = destinationLocation.lon - currentLocation.lon;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(currentLocation.lat) * cos(destinationLocation.lat) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = EARTH_RADIUS * c;
}

void display() {
    printf("Current location: %.2f°N %.2f°E\n", currentLocation.lat, currentLocation.lon);
    printf("Destination location: %.2f°N %.2f°E\n", destinationLocation.lat, destinationLocation.lon);
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f°\n", bearing);
}

int main() {
    init();
    calculateDistance();
    calculateBearing();
    display();
    return 0;
}