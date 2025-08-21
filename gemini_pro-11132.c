//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define the GPS coordinate struct
typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinate;

// Create a function to calculate the distance between two GPS coordinates
double calculateDistance(GPS_Coordinate coord1, GPS_Coordinate coord2) {
    double dx = coord2.longitude - coord1.longitude;
    double dy = coord2.latitude - coord1.latitude;
    return sqrt(dx * dx + dy * dy);
}

// Create a function to simulate GPS navigation
void simulateNavigation(GPS_Coordinate start, GPS_Coordinate end) {
    // Initialize the current GPS coordinate
    GPS_Coordinate current = start;

    // Calculate the distance to the destination
    double distance = calculateDistance(current, end);

    // Simulate movement towards the destination
    while (distance > 0.01) {
        // Calculate the direction to the destination
        double dx = end.longitude - current.longitude;
        double dy = end.latitude - current.latitude;
        double angle = atan2(dy, dx);

        // Move forward by a small amount
        current.longitude += 0.001 * cos(angle);
        current.latitude += 0.001 * sin(angle);

        // Calculate the remaining distance
        distance = calculateDistance(current, end);

        // Print the current GPS coordinate
        printf("Current GPS coordinate: (%f, %f)\n", current.latitude, current.longitude);
    }

    // Print the destination reached message
    printf("Destination reached!\n");
}

// Main function
int main() {
    // Define the start and end GPS coordinates
    GPS_Coordinate start = {37.7749, -122.4194};
    GPS_Coordinate end = {37.7868, -122.3997};

    // Simulate GPS navigation
    simulateNavigation(start, end);

    return 0;
}