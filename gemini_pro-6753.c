//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the GPS accuracy in meters
#define GPS_ACCURACY 10

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the waypoint structure
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint;

// Define the GPS simulation function
void gps_simulation(waypoint *waypoints, int num_waypoints) {
    // Initialize the current position
    double current_latitude = waypoints[0].latitude;
    double current_longitude = waypoints[0].longitude;

    // Simulate the GPS navigation
    for (int i = 1; i < num_waypoints; i++) {
        // Calculate the distance between the current position and the next waypoint
        double distance = acos(sin(current_latitude) * sin(waypoints[i].latitude) + cos(current_latitude) * cos(waypoints[i].latitude) * cos(waypoints[i].longitude - current_longitude)) * EARTH_RADIUS;

        // Add GPS accuracy to the distance
        distance += GPS_ACCURACY;

        // Calculate the bearing from the current position to the next waypoint
        double bearing = atan2(waypoints[i].longitude - current_longitude, waypoints[i].latitude - current_latitude);

        // Update the current position
        current_latitude = waypoints[i].latitude;
        current_longitude = waypoints[i].longitude;

        // Print the current position and bearing
        printf("Current position: %.6f, %.6f\n", current_latitude, current_longitude);
        printf("Bearing to next waypoint: %.2f degrees\n", bearing * 180 / M_PI);
    }
}

// Define the main function
int main() {
    // Define the waypoints
    waypoint waypoints[MAX_WAYPOINTS] = {
        {37.7749, -122.4194},
        {37.7633, -122.4259},
        {37.7702, -122.4497},
        {37.7602, -122.4591}
    };

    // Get the number of waypoints
    int num_waypoints = sizeof(waypoints) / sizeof(waypoints[0]);

    // Simulate the GPS navigation
    gps_simulation(waypoints, num_waypoints);

    return 0;
}