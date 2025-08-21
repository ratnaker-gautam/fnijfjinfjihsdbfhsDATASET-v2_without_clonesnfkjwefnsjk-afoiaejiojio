//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Earth's radius in meters
#define EARTH_RADIUS 6371000

// Structure to represent a point on the Earth's surface
typedef struct {
    double latitude;  // Latitude in degrees
    double longitude; // Longitude in degrees
} Point;

// Recursive function to calculate the distance between two points on the Earth's surface using the Haversine formula
double haversine(Point p1, Point p2) {
    // Convert degrees to radians
    double lat1 = p1.latitude * M_PI / 180;
    double lon1 = p1.longitude * M_PI / 180;
    double lat2 = p2.latitude * M_PI / 180;
    double lon2 = p2.longitude * M_PI / 180;

    // Calculate the difference in latitude and longitude
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Calculate the square of half the chord length
    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);

    // Calculate the distance
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Recursive function to simulate GPS navigation
void navigate(Point current, Point destination) {
    // Calculate the distance to the destination
    double distance = haversine(current, destination);

    // Print the distance to the destination
    printf("Distance to destination: %.2f meters\n", distance);

    // If the distance is less than 10 meters, we have arrived at the destination
    if (distance < 10) {
        printf("Arrived at destination!\n");
        return;
    }

    // Calculate the bearing to the destination
    double bearing = atan2(destination.longitude - current.longitude, destination.latitude - current.latitude);

    // Convert bearing to degrees
    bearing = bearing * 180 / M_PI;

    // Print the bearing to the destination
    printf("Bearing to destination: %.2f degrees\n", bearing);

    // Update the current position
    current.latitude += 0.001 * cos(bearing);
    current.longitude += 0.001 * sin(bearing);

    // Recursively call the navigate function
    navigate(current, destination);
}

int main() {
    // Define the starting point
    Point start = {37.785834, -122.406417};

    // Define the destination
    Point destination = {37.781151, -122.419416};

    // Navigate to the destination
    navigate(start, destination);

    return 0;
}