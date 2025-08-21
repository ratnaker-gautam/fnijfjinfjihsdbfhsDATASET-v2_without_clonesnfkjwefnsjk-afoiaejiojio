//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the Earth's radius in kilometers.
#define EARTH_RADIUS 6371

// Define the maximum speed in kilometers per hour.
#define MAX_SPEED 120

// Define the number of waypoints.
#define NUM_WAYPOINTS 10

// Define the waypoint struct.
typedef struct Waypoint {
    double latitude;
    double longitude;
} Waypoint;

// Create an array of waypoints.
Waypoint waypoints[NUM_WAYPOINTS] = {
    {37.7749, -122.4194}, // San Francisco
    {37.3323, -122.0312}, // Palo Alto
    {37.4224, -122.0841}, // Mountain View
    {37.3860, -122.0838}, // Sunnyvale
    {37.4892, -122.2399}, // Redwood City
    {37.5485, -122.2960}, // Daly City
    {37.7071, -122.4926}, // Sausalito
    {37.8199, -122.4783}, // Tiburon
    {37.8651, -122.4997}, // Angel Island
    {37.8268, -122.5122}  // Alcatraz Island
};

// Get the current time in seconds.
double get_time() {
    return time(NULL);
}

// Calculate the distance between two waypoints.
double distance(Waypoint waypoint1, Waypoint waypoint2) {
    // Convert the latitudes and longitudes to radians.
    double latitude1 = waypoint1.latitude * M_PI / 180;
    double longitude1 = waypoint1.longitude * M_PI / 180;
    double latitude2 = waypoint2.latitude * M_PI / 180;
    double longitude2 = waypoint2.longitude * M_PI / 180;

    // Calculate the difference between the latitudes and longitudes.
    double delta_latitude = latitude2 - latitude1;
    double delta_longitude = longitude2 - longitude1;

    // Calculate the distance using the haversine formula.
    double a = sin(delta_latitude / 2) * sin(delta_latitude / 2) + cos(latitude1) * cos(latitude2) * sin(delta_longitude / 2) * sin(delta_longitude / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Calculate the speed between two waypoints.
double speed(double distance, double time) {
    return distance / time;
}

// Simulate GPS navigation.
void navigate() {
    // Get the current time.
    double start_time = get_time();

    // Get the current waypoint.
    int current_waypoint = 0;

    // Loop until we reach the final waypoint.
    while (current_waypoint < NUM_WAYPOINTS - 1) {
        // Get the next waypoint.
        Waypoint next_waypoint = waypoints[current_waypoint + 1];

        // Calculate the distance to the next waypoint.
        double distance_to_next_waypoint = distance(waypoints[current_waypoint], next_waypoint);

        // Calculate the time it will take to reach the next waypoint.
        double time_to_next_waypoint = distance_to_next_waypoint / MAX_SPEED;

        // Update the current time.
        start_time += time_to_next_waypoint;

        // Print the current location and time.
        printf("Current location: %.6f, %.6f\n", waypoints[current_waypoint].latitude, waypoints[current_waypoint].longitude);
        printf("Current time: %.0f\n", start_time);

        // Update the current waypoint.
        current_waypoint++;
    }

    // Print the final location and time.
    printf("Final location: %.6f, %.6f\n", waypoints[current_waypoint].latitude, waypoints[current_waypoint].longitude);
    printf("Final time: %.0f\n", start_time);
}

// Main function.
int main() {
    // Simulate GPS navigation.
    navigate();

    return 0;
}