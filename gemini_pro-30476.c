//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Define the GPS accuracy in meters
#define GPS_ACCURACY 10

// Define the number of waypoints in the navigation route
#define NUM_WAYPOINTS 5

// Define the waypoint struct
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint_t;

// Define the navigation route
waypoint_t waypoints[NUM_WAYPOINTS] = {
    {37.7749, -122.4194}, // San Francisco
    {37.3323, -122.0312}, // Mountain View
    {37.4224, -122.0841}, // Palo Alto
    {37.3825, -121.9550}, // Sunnyvale
    {37.2969, -121.8193}  // Cupertino
};

// Define the GPS receiver function
double get_gps_latitude() {
    // Generate a random latitude within the GPS accuracy
    return waypoints[rand() % NUM_WAYPOINTS].latitude + (rand() % (GPS_ACCURACY * 2) - GPS_ACCURACY) / 1000.0;
}

// Define the GPS receiver function
double get_gps_longitude() {
    // Generate a random longitude within the GPS accuracy
    return waypoints[rand() % NUM_WAYPOINTS].longitude + (rand() % (GPS_ACCURACY * 2) - GPS_ACCURACY) / 1000.0;
}

// Define the navigation function
void navigate(double latitude, double longitude, waypoint_t destination) {
    // Calculate the distance to the destination in kilometers
    double distance = acos(sin(latitude * M_PI / 180) * sin(destination.latitude * M_PI / 180) + cos(latitude * M_PI / 180) * cos(destination.latitude * M_PI / 180) * cos((destination.longitude - longitude) * M_PI / 180)) * EARTH_RADIUS;

    // Calculate the bearing to the destination in degrees
    double bearing = atan2(sin((destination.longitude - longitude) * M_PI / 180) * cos(destination.latitude * M_PI / 180), cos(latitude * M_PI / 180) * sin(destination.latitude * M_PI / 180) - sin(latitude * M_PI / 180) * cos(destination.latitude * M_PI / 180) * cos((destination.longitude - longitude) * M_PI / 180)) * 180 / M_PI;

    // Print the navigation instructions
    printf("Navigate %.1f kilometers at a bearing of %.1f degrees to reach your destination.\n", distance, bearing);
}

// Main function
int main() {
    // Get the current GPS location
    double latitude = get_gps_latitude();
    double longitude = get_gps_longitude();

    // Print the current GPS location
    printf("Current GPS location: %.6f, %.6f\n", latitude, longitude);

    // Iterate through the waypoints in the navigation route
    for (int i = 0; i < NUM_WAYPOINTS; i++) {
        // Navigate to the next waypoint
        navigate(latitude, longitude, waypoints[i]);

        // Update the current GPS location
        latitude = waypoints[i].latitude;
        longitude = waypoints[i].longitude;
    }

    // Print the destination reached message
    printf("Destination reached!\n");

    return 0;
}