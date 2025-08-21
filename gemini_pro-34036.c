//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a GPS point
typedef struct {
    double latitude;
    double longitude;
} GPSPoint;

// Function to calculate the distance between two GPS points
double calculateDistance(GPSPoint point1, GPSPoint point2) {
    double dx = point2.longitude - point1.longitude;
    double dy = point2.latitude - point1.latitude;
    return sqrt(dx * dx + dy * dy);
}

// Function to simulate GPS navigation
void gpsNavigation(GPSPoint start, GPSPoint end) {
    // Initialize the current position
    GPSPoint current = start;

    // Calculate the distance to the destination
    double distance = calculateDistance(start, end);

    // Print the initial instructions
    printf("Starting GPS navigation from (%f, %f) to (%f, %f).\n", start.latitude, start.longitude, end.latitude, end.longitude);
    printf("Distance to destination: %.2f miles.\n", distance);

    // Main navigation loop
    while (distance > 0.1) {
        // Calculate the next step towards the destination
        double stepSize = 0.1;
        double dx = (end.longitude - current.longitude) / distance;
        double dy = (end.latitude - current.latitude) / distance;
        GPSPoint nextStep = {
            .latitude = current.latitude + dy * stepSize,
            .longitude = current.longitude + dx * stepSize
        };

        // Update the current position
        current = nextStep;

        // Calculate the remaining distance
        distance = calculateDistance(current, end);

        // Print the current instructions
        printf("Turn %s onto %s.\n", dx > 0 ? "right" : "left", "Main Street");
        printf("Distance to destination: %.2f miles.\n", distance);
    }

    // Print the final instructions
    printf("You have reached your destination at (%f, %f).\n", end.latitude, end.longitude);
}

// Main function
int main() {
    // Set the starting and ending points
    GPSPoint start = {
        .latitude = 37.7749,
        .longitude = -122.4194
    };
    GPSPoint end = {
        .latitude = 37.7868,
        .longitude = -122.4064
    };

    // Start the GPS navigation
    gpsNavigation(start, end);

    return 0;
}