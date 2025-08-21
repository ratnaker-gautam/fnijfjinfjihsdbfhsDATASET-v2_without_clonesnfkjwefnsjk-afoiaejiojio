//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the structure of a waypoint
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint;

// Define the structure of a GPS navigation system
typedef struct gps {
    waypoint current_waypoint;
    waypoint destination_waypoint;
    double distance_to_destination;
    double bearing_to_destination;
} gps;

// Function to initialize the GPS navigation system
void gps_init(gps *gps, waypoint current_waypoint, waypoint destination_waypoint) {
    gps->current_waypoint = current_waypoint;
    gps->destination_waypoint = destination_waypoint;
    gps->distance_to_destination = sqrt(pow(gps->destination_waypoint.latitude - gps->current_waypoint.latitude, 2) + pow(gps->destination_waypoint.longitude - gps->current_waypoint.longitude, 2));
    gps->bearing_to_destination = atan2(gps->destination_waypoint.latitude - gps->current_waypoint.latitude, gps->destination_waypoint.longitude - gps->current_waypoint.longitude);
}

// Function to update the GPS navigation system
void gps_update(gps *gps, double latitude, double longitude) {
    gps->current_waypoint.latitude = latitude;
    gps->current_waypoint.longitude = longitude;
    gps->distance_to_destination = sqrt(pow(gps->destination_waypoint.latitude - gps->current_waypoint.latitude, 2) + pow(gps->destination_waypoint.longitude - gps->current_waypoint.longitude, 2));
    gps->bearing_to_destination = atan2(gps->destination_waypoint.latitude - gps->current_waypoint.latitude, gps->destination_waypoint.longitude - gps->current_waypoint.longitude);
}

// Function to get the distance to the destination
double gps_get_distance_to_destination(gps *gps) {
    return gps->distance_to_destination;
}

// Function to get the bearing to the destination
double gps_get_bearing_to_destination(gps *gps) {
    return gps->bearing_to_destination;
}

// Function to navigate to the destination
void gps_navigate_to_destination(gps *gps) {
    // Check if we have reached the destination
    if (gps->distance_to_destination <= 0.01) {
        printf("You have reached your destination!\n");
        return;
    }

    // Update the GPS navigation system
    gps_update(gps, gps->current_waypoint.latitude + 0.01 * cos(gps->bearing_to_destination), gps->current_waypoint.longitude + 0.01 * sin(gps->bearing_to_destination));

    // Recursively call the navigate_to_destination function
    gps_navigate_to_destination(gps);
}

// Main function
int main() {
    // Define the waypoints
    waypoint current_waypoint = {37.7749, -122.4194};
    waypoint destination_waypoint = {37.7729, -122.4155};

    // Initialize the GPS navigation system
    gps gps;
    gps_init(&gps, current_waypoint, destination_waypoint);

    // Navigate to the destination
    gps_navigate_to_destination(&gps);

    return 0;
}