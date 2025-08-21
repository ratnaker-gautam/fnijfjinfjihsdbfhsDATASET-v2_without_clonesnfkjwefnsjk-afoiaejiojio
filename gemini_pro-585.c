//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371000 // in meters

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate end;
} Route;

// Calculate the distance between two coordinates using the Haversine formula
double haversine(Coordinate c1, Coordinate c2) {
    double dLat = (c2.latitude - c1.latitude) * M_PI / 180;
    double dLon = (c2.longitude - c1.longitude) * M_PI / 180;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(c1.latitude * M_PI / 180) * cos(c2.latitude * M_PI / 180) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Generate a random route within a specified bounding box
Route generateRoute(double minLat, double maxLat, double minLon, double maxLon) {
    Route route;
    route.start.latitude = minLat + (maxLat - minLat) * (double)rand() / RAND_MAX;
    route.start.longitude = minLon + (maxLon - minLon) * (double)rand() / RAND_MAX;
    route.end.latitude = minLat + (maxLat - minLat) * (double)rand() / RAND_MAX;
    route.end.longitude = minLon + (maxLon - minLon) * (double)rand() / RAND_MAX;
    return route;
}

// Simulate GPS navigation along a route
void navigate(Route route) {
    double distance = haversine(route.start, route.end);
    double traveledDistance = 0;
    while (traveledDistance < distance) {
        // Update the current position
        double deltaLat = (route.end.latitude - route.start.latitude) * traveledDistance / distance;
        double deltaLon = (route.end.longitude - route.start.longitude) * traveledDistance / distance;
        Coordinate currentPosition;
        currentPosition.latitude = route.start.latitude + deltaLat;
        currentPosition.longitude = route.start.longitude + deltaLon;

        // Display the current position and the remaining distance
        printf("Current position: (%lf, %lf)\n", currentPosition.latitude, currentPosition.longitude);
        printf("Remaining distance: %lf meters\n", distance - traveledDistance);

        // Update the traveled distance
        traveledDistance += 10; // assume the GPS updates every 10 meters
    }

    // Arrived at the destination
    printf("Arrived at the destination: (%lf, %lf)\n", route.end.latitude, route.end.longitude);
}

int main() {
    // Define the bounding box for the route
    double minLat = 40.0;
    double maxLat = 50.0;
    double minLon = -120.0;
    double maxLon = -110.0;

    // Generate a random route
    Route route = generateRoute(minLat, maxLat, minLon, maxLon);

    // Simulate GPS navigation along the route
    navigate(route);

    return 0;
}