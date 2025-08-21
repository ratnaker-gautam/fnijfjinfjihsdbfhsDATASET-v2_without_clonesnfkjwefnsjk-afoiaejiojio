//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.0

typedef struct {
    double latitude;
    double longitude;
} coordinate;

double distance(coordinate c1, coordinate c2) {
    double dLat = (c2.latitude - c1.latitude) * M_PI / 180.0;
    double dLon = (c2.longitude - c1.longitude) * M_PI / 180.0;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(c1.latitude * M_PI / 180.0) * cos(c2.latitude * M_PI / 180.0) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    // Initialize the GPS receiver
    coordinate currentPosition = {0.0, 0.0};
    double speed = 0.0;
    double bearing = 0.0;

    // Main loop
    while (1) {
        // Read the current position and speed from the GPS receiver
        // ...

        // Update the current position
        currentPosition.latitude += speed * cos(bearing * M_PI / 180.0) * 60.0 / 60.0;
        currentPosition.longitude += speed * sin(bearing * M_PI / 180.0) * 60.0 / 60.0 / cos(currentPosition.latitude * M_PI / 180.0);

        // Display the current position and speed
        printf("Current position: (%f, %f)\n", currentPosition.latitude, currentPosition.longitude);
        printf("Current speed: %f mph\n", speed * 60.0);

        // Check if the destination has been reached
        coordinate destination = {40.7128, -74.0059}; // New York City
        if (distance(currentPosition, destination) < 0.1) {
            printf("Destination reached!\n");
            break;
        }

        // Update the bearing
        // ...

        // Update the speed
        // ...
    }

    return 0;
}