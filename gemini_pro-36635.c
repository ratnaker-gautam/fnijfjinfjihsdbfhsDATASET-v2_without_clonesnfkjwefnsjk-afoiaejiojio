//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01    // Earth's radius in kilometers

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;     // Latitude in degrees
    double longitude;    // Longitude in degrees
} gps_coordinate;

// Function to calculate the distance between two GPS coordinates using the Haversine formula
double calculate_distance(gps_coordinate coord1, gps_coordinate coord2) {
    // Convert degrees to radians
    double lat1_rad = coord1.latitude * M_PI / 180.0;
    double lon1_rad = coord1.longitude * M_PI / 180.0;
    double lat2_rad = coord2.latitude * M_PI / 180.0;
    double lon2_rad = coord2.longitude * M_PI / 180.0;

    // Calculate the difference in latitudes and longitudes
    double dLat = lat2_rad - lat1_rad;
    double dLon = lon2_rad - lon1_rad;

    // Calculate the central angle using the Haversine formula
    double a = pow(sin(dLat / 2), 2) + cos(lat1_rad) * cos(lat2_rad) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    // Calculate the distance using the central angle and Earth's radius
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to simulate GPS navigation using a list of waypoints
void simulate_navigation(gps_coordinate *waypoints, int num_waypoints) {
    // Initialize the current position
    gps_coordinate current_position;
    current_position.latitude = waypoints[0].latitude;
    current_position.longitude = waypoints[0].longitude;

    // Loop through the waypoints
    for (int i = 1; i < num_waypoints; i++) {
        // Calculate the distance to the next waypoint
        double distance = calculate_distance(current_position, waypoints[i]);

        // Calculate the bearing to the next waypoint
        double bearing = atan2(waypoints[i].longitude - current_position.longitude, waypoints[i].latitude - current_position.latitude);

        // Print the navigation instructions
        printf("Heading: %.1f degrees\n", bearing * 180.0 / M_PI);
        printf("Distance: %.1f kilometers\n", distance);

        // Update the current position
        current_position = waypoints[i];
    }
}

int main() {
    // Define a list of waypoints
    gps_coordinate waypoints[] = {
        {40.7127, -74.0059},    // New York City
        {41.8781, -87.6298},    // Chicago
        {37.7749, -122.4194},   // San Francisco
        {47.6062, -122.3321}    // Seattle
    };

    // Simulate GPS navigation
    simulate_navigation(waypoints, sizeof(waypoints) / sizeof(waypoints[0]));

    return 0;
}