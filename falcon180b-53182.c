//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the earth's radius in meters
#define EARTH_RADIUS 6371000

struct Location {
    double latitude;
    double longitude;
};

void calculateDistance(struct Location location1, struct Location location2, double *distance) {
    // Calculate the distance between two locations using the Haversine formula
    double dlat = location2.latitude - location1.latitude;
    double dlon = location2.longitude - location1.longitude;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(location1.latitude) * cos(location2.latitude) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    *distance = EARTH_RADIUS * c;
}

void simulateGPS(struct Location startLocation, struct Location endLocation, int numPoints) {
    double distance = 0;
    double stepSize = (endLocation.latitude - startLocation.latitude) / numPoints;
    double currentLatitude = startLocation.latitude;
    double currentLongitude = startLocation.longitude;

    printf("Simulating GPS navigation from (%f, %f) to (%f, %f) with %d points...\n", startLocation.latitude, startLocation.longitude, endLocation.latitude, endLocation.longitude, numPoints);

    for (int i = 0; i < numPoints; i++) {
        printf("Point %d: (%f, %f)\n", i + 1, currentLatitude, currentLongitude);
        calculateDistance(startLocation, (struct Location){currentLatitude, currentLongitude}, &distance);
        printf("Distance traveled: %.2f meters\n", distance);
        currentLatitude += stepSize;
        currentLongitude += stepSize * cos(currentLatitude * M_PI / 180);
    }
}

int main() {
    srand(time(NULL));

    // Define start and end locations
    struct Location startLocation = {37.7749, -122.4194};
    struct Location endLocation = {40.7128, -74.0060};

    // Simulate GPS navigation with 100 points
    simulateGPS(startLocation, endLocation, 100);

    return 0;
}