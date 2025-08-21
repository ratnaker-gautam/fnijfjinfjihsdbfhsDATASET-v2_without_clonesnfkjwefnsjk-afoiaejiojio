//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Struct to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Function to calculate distance between two GPS coordinates in kilometers
double calculateDistance(GPSCoordinate* coordinate1, GPSCoordinate* coordinate2) {
    double dLat = coordinate2->latitude - coordinate1->latitude;
    double dLon = coordinate2->longitude - coordinate1->longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(coordinate1->latitude) * cos(coordinate2->latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371 * c; // Earth's radius in kilometers
}

// Function to calculate bearing between two GPS coordinates in degrees
double calculateBearing(GPSCoordinate* coordinate1, GPSCoordinate* coordinate2) {
    double dLon = coordinate2->longitude - coordinate1->longitude;
    double y = sin(dLon) * cos(coordinate2->latitude);
    double x = cos(coordinate1->latitude) * sin(coordinate2->latitude) - sin(coordinate1->latitude) * cos(coordinate2->latitude) * cos(dLon);
    double bearing = atan2(y, x);
    return bearing * 180 / PI;
}

// Function to print a GPS coordinate in the format "latitude,longitude"
void printCoordinate(GPSCoordinate* coordinate) {
    printf("%lf,%lf", coordinate->latitude, coordinate->longitude);
}

// Function to simulate GPS navigation between two points
void simulateNavigation(GPSCoordinate* start, GPSCoordinate* end) {
    double distance = calculateDistance(start, end);
    double bearing = calculateBearing(start, end);
    printf("Starting at ");
    printCoordinate(start);
    printf(" and navigating to ");
    printCoordinate(end);
    printf(" which is %.2lf kilometers away and bearing %.2lf degrees.\n", distance, bearing);
}

int main() {
    srand(time(NULL));

    // Define start and end points
    GPSCoordinate start = {rand() % 360 - 180, rand() % 180 - 90};
    GPSCoordinate end = {rand() % 360 - 180, rand() % 180 - 90};

    // Simulate navigation
    simulateNavigation(&start, &end);

    return 0;
}