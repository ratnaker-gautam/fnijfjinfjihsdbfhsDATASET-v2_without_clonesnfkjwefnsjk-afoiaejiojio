//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
/*
 * GPS Navigation Simulation Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 100

// Waypoint structure
struct Waypoint {
    double latitude;
    double longitude;
    char name[32];
};

// Global variables
struct Waypoint waypoints[MAX_WAYPOINTS];
int num_waypoints = 0;
double current_latitude = 0.0;
double current_longitude = 0.0;

// Function to add a waypoint
void addWaypoint(double latitude, double longitude, char *name) {
    waypoints[num_waypoints].latitude = latitude;
    waypoints[num_waypoints].longitude = longitude;
    strcpy(waypoints[num_waypoints].name, name);
    num_waypoints++;
}

// Function to get the distance between two points
double getDistance(double lat1, double lon1, double lat2, double lon2) {
    double theta = lon1 - lon2;
    double dist = sin(lat1) * sin(lat2) + cos(lat1) * cos(lat2) * cos(theta);
    dist = acos(dist);
    dist = dist * 60 * 1.1515;
    return dist;
}

// Function to calculate the closest waypoint
struct Waypoint *getClosestWaypoint() {
    double min_distance = 10000000000.0;
    int min_index = -1;
    for (int i = 0; i < num_waypoints; i++) {
        double distance = getDistance(current_latitude, current_longitude, waypoints[i].latitude, waypoints[i].longitude);
        if (distance < min_distance) {
            min_distance = distance;
            min_index = i;
        }
    }
    return &waypoints[min_index];
}

// Main program
int main() {
    // Add some waypoints
    addWaypoint(37.7749, -122.4194, "San Francisco");
    addWaypoint(37.3719, -122.0262, "Berkeley");
    addWaypoint(37.7905, -122.402, "Oakland");

    // Set the current location
    current_latitude = 37.7749;
    current_longitude = -122.4194;

    // Get the closest waypoint
    struct Waypoint *closest_waypoint = getClosestWaypoint();

    // Print the name of the closest waypoint
    printf("Closest waypoint: %s\n", closest_waypoint->name);

    return 0;
}