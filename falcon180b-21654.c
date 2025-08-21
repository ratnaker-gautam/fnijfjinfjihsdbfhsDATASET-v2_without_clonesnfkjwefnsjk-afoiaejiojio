//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.01 // Earth's radius in km
#define DEG_TO_RAD (PI/180.0)
#define RAD_TO_DEG (180.0/PI)

typedef struct {
    double lat;
    double lon;
} Coordinate;

Coordinate currentCoordinate, destinationCoordinate;
double distance;
double bearing;

void init() {
    srand(time(NULL));
    currentCoordinate.lat = rand() % 90 - 45;
    currentCoordinate.lon = rand() % 180 - 90;
    destinationCoordinate.lat = rand() % 90 - 45;
    destinationCoordinate.lon = rand() % 180 - 90;
    distance = 0;
    bearing = 0;
}

void calculateDistanceAndBearing() {
    double dLat = destinationCoordinate.lat - currentCoordinate.lat;
    double dLon = destinationCoordinate.lon - currentCoordinate.lon;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(currentCoordinate.lat * DEG_TO_RAD) * cos(destinationCoordinate.lat * DEG_TO_RAD) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = RADIUS * c;
    bearing = RAD_TO_DEG * atan2(sin(dLon) * cos(currentCoordinate.lat * DEG_TO_RAD), cos(destinationCoordinate.lat * DEG_TO_RAD) * sin(currentCoordinate.lat * DEG_TO_RAD) - sin(destinationCoordinate.lat * DEG_TO_RAD) * cos(currentCoordinate.lat * DEG_TO_RAD) * cos(dLon));
}

void printCoordinate(Coordinate coordinate) {
    printf("%.2f°N %.2f°E\n", coordinate.lat * RAD_TO_DEG, coordinate.lon * RAD_TO_DEG);
}

int main() {
    init();
    calculateDistanceAndBearing();
    printf("Current coordinate: ");
    printCoordinate(currentCoordinate);
    printf("Destination coordinate: ");
    printCoordinate(destinationCoordinate);
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f°\n", bearing);
    return 0;
}