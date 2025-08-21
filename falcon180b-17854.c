//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

// Define GPS coordinate structure
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Define GPS route structure
typedef struct {
    GPSCoordinate start;
    GPSCoordinate end;
} GPSTrack;

double calculateDistance(GPSCoordinate start, GPSCoordinate end) {
    double dLat = end.latitude - start.latitude;
    double dLon = end.longitude - start.longitude;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(start.latitude) * cos(end.latitude) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    // Define GPS coordinates
    GPSCoordinate start = {37.7749, -122.4194};
    GPSCoordinate end = {40.7128, -74.0060};

    // Define GPS route
    GPSTrack route = {start, end};

    // Calculate distance between start and end points
    double distance = calculateDistance(route.start, route.end);

    // Calculate time to travel the route based on distance and speed limit
    double time = distance / 65.0; // 65 mph speed limit

    // Calculate fuel consumption based on distance and fuel efficiency
    double fuelConsumption = distance / 25.0; // 25 miles per gallon fuel efficiency

    // Display results
    printf("GPS Navigation Simulation\n");
    printf("-------------------------\n");
    printf("Starting point: %f, %f\n", route.start.latitude, route.start.longitude);
    printf("Ending point: %f, %f\n", route.end.latitude, route.end.longitude);
    printf("Distance: %.2f miles\n", distance);
    printf("Time: %.2f hours\n", time);
    printf("Fuel consumption: %.2f gallons\n", fuelConsumption);

    return 0;
}