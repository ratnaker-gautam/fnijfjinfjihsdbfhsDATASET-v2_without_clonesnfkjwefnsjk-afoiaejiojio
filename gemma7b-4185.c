//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    double lat;
    double lng;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS] = {
    {40.732281, -74.005262, "Times Square"},
    {40.748288, -73.990612, "Empire State Building"},
    {40.712881, -74.001822, "The Central Park Zoo"},
    {40.700222, -73.996612, "The Brooklyn Bridge"},
    {40.738881, -73.983822, "The Metropolitan Museum of Art"}
};

int main() {
    int current_waypoint = 0;
    double current_latitude = waypoints[current_waypoint].lat;
    double current_longitude = waypoints[current_waypoint].lng;

    // Simulate GPS navigation by displaying current location and heading towards next waypoint
    while (current_waypoint < MAX_WAYPOINTS - 1) {
        // Display current location
        printf("Current location: %.6f, %.6f\n", current_latitude, current_longitude);

        // Calculate bearing towards next waypoint
        double bearing = atan2(waypoints[current_waypoint + 1].lat - current_latitude, waypoints[current_waypoint + 1].lng - current_longitude) * 180.0 / M_PI;

        // Display heading towards next waypoint
        printf("Heading: %.2f degrees\n", bearing);

        // Simulate progress towards next waypoint
        current_latitude += 0.01 * sin(bearing * M_PI / 180.0);
        current_longitude += 0.01 * cos(bearing * M_PI / 180.0);

        // Increment current waypoint
        current_waypoint++;

        // Pause for simulation
        sleep(1);
    }

    // Display final destination
    printf("Final destination: %.6f, %.6f\n", waypoints[current_waypoint].lat, waypoints[current_waypoint].lng);

    return 0;
}