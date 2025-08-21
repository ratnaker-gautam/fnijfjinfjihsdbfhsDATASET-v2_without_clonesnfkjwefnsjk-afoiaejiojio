//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPScoord;

// Function to calculate the distance between two GPS coordinates
double distance(GPScoord coord1, GPScoord coord2) {
    double dLat = (coord2.latitude - coord1.latitude) * (PI / 180.0);
    double dLon = (coord2.longitude - coord1.longitude) * (PI / 180.0);

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(coord1.latitude * (PI / 180.0)) * cos(coord2.latitude * (PI / 180.0)) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return 6371 * c; // Earth's radius in kilometers
}

// Function to simulate GPS navigation
void gpsNavigation(GPScoord start, GPScoord destination) {
    double currentDistance = distance(start, destination);

    while (currentDistance > 0.1) { // Assuming a minimum accuracy of 100 meters
        // Calculate the bearing (direction) to the destination
        double bearing = atan2(destination.longitude - start.longitude, destination.latitude - start.latitude) * (180.0 / PI);

        // Move in the direction of the bearing
        start.latitude += 0.001 * cos(bearing * (PI / 180.0));
        start.longitude += 0.001 * sin(bearing * (PI / 180.0));

        // Calculate the new distance to the destination
        currentDistance = distance(start, destination);

        // Print out the current position and distance to the destination
        printf("Current position: (%lf, %lf)\n", start.latitude, start.longitude);
        printf("Distance to destination: %lf km\n", currentDistance);
    }

    // Arrival at the destination
    printf("Arrived at destination!\n");
}

int main() {
    // Define the starting and destination coordinates
    GPScoord start = {37.7749, -122.4194};
    GPScoord destination = {37.7868, -122.4064};

    // Simulate GPS navigation
    gpsNavigation(start, destination);

    return 0;
}