//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the structure of a waypoint
typedef struct {
    double latitude;
    double longitude;
} waypoint;

// Define the structure of a route
typedef struct {
    int num_waypoints;
    waypoint waypoints[MAX_WAYPOINTS];
} route;

// Function to calculate the distance between two waypoints
double calculate_distance(waypoint waypoint1, waypoint waypoint2) {
    // Convert the latitudes and longitudes to radians
    double lat1 = waypoint1.latitude * M_PI / 180;
    double lon1 = waypoint1.longitude * M_PI / 180;
    double lat2 = waypoint2.latitude * M_PI / 180;
    double lon2 = waypoint2.longitude * M_PI / 180;

    // Calculate the difference in latitudes and longitudes
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    // Calculate the distance using the Haversine formula
    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

// Function to calculate the total distance of a route
double calculate_total_distance(route route) {
    double total_distance = 0;
    for (int i = 0; i < route.num_waypoints - 1; i++) {
        total_distance += calculate_distance(route.waypoints[i], route.waypoints[i + 1]);
    }
    return total_distance;
}

// Function to print a route
void print_route(route route) {
    printf("Route:\n");
    for (int i = 0; i < route.num_waypoints; i++) {
        printf("Waypoint %d: (%.6f, %.6f)\n", i + 1, route.waypoints[i].latitude, route.waypoints[i].longitude);
    }
    printf("Total distance: %.2f km\n", calculate_total_distance(route));
}

// Main function
int main() {
    // Create a route with 3 waypoints
    route route = {
        .num_waypoints = 3,
        .waypoints = {
            {40.7127, -74.0059},
            {41.8902, -87.6298},
            {37.7749, -122.4194},
        }
    };

    // Print the route
    print_route(route);

    return 0;
}