//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    double lat;
    double lon;
};

struct Route {
    struct Point start;
    struct Point end;
};

int main() {
    // Define a set of waypoints.
    struct Point waypoints[] = {
        {37.774929, -122.419416},
        {37.763342, -122.428244},
        {37.760881, -122.433081},
        {37.758386, -122.437786},
        {37.755926, -122.442451}
    };

    // Define the desired route.
    struct Route route = {
        .start = waypoints[0],
        .end = waypoints[4]
    };

    // Simulate GPS navigation.
    double currentLat = route.start.lat;
    double currentLon = route.start.lon;
    double targetLat = route.end.lat;
    double targetLon = route.end.lon;

    while (currentLat != targetLat || currentLon != targetLon) {
        // Calculate the bearing between the current location and the target location.
        double bearing = atan2(targetLat - currentLat, targetLon - currentLon) * 180 / PI;

        // Calculate the distance between the current location and the target location.
        double distance = sqrt(pow(targetLat - currentLat, 2) + pow(targetLon - currentLon, 2));

        // Display the navigation instructions.
        printf("Bearing: %.2f degrees, Distance: %.2f miles\n", bearing, distance);

        // Update the current location.
        currentLat = currentLat + distance * sin(bearing * PI / 180);
        currentLon = currentLon + distance * cos(bearing * PI / 180);
    }

    // Display the final message.
    printf("You have reached your destination.\n");

    return 0;
}