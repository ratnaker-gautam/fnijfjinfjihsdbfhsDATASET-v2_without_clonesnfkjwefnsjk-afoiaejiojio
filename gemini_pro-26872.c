//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371.0

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the waypoint structure
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint;

// Define the GPS navigation system structure
typedef struct gps_navigation_system {
    waypoint waypoints[MAX_WAYPOINTS];
    int num_waypoints;
    waypoint current_waypoint;
    double current_latitude;
    double current_longitude;
    double distance_to_destination;
    double bearing_to_destination;
} gps_navigation_system;

// Function to initialize the GPS navigation system
void initialize_gps_navigation_system(gps_navigation_system *gps) {
    // Initialize the waypoints array
    for (int i = 0; i < MAX_WAYPOINTS; i++) {
        gps->waypoints[i].latitude = 0.0;
        gps->waypoints[i].longitude = 0.0;
    }

    // Initialize the number of waypoints
    gps->num_waypoints = 0;

    // Initialize the current waypoint
    gps->current_waypoint.latitude = 0.0;
    gps->current_waypoint.longitude = 0.0;

    // Initialize the current latitude and longitude
    gps->current_latitude = 0.0;
    gps->current_longitude = 0.0;

    // Initialize the distance to destination
    gps->distance_to_destination = 0.0;

    // Initialize the bearing to destination
    gps->bearing_to_destination = 0.0;
}

// Function to add a waypoint to the GPS navigation system
void add_waypoint(gps_navigation_system *gps, double latitude, double longitude) {
    // Check if the number of waypoints has reached the maximum
    if (gps->num_waypoints == MAX_WAYPOINTS) {
        printf("Error: The maximum number of waypoints has been reached.\n");
        return;
    }

    // Add the waypoint to the array
    gps->waypoints[gps->num_waypoints].latitude = latitude;
    gps->waypoints[gps->num_waypoints].longitude = longitude;

    // Increment the number of waypoints
    gps->num_waypoints++;
}

// Function to set the current waypoint
void set_current_waypoint(gps_navigation_system *gps, int index) {
    // Check if the index is valid
    if (index < 0 || index >= gps->num_waypoints) {
        printf("Error: Invalid waypoint index.\n");
        return;
    }

    // Set the current waypoint
    gps->current_waypoint = gps->waypoints[index];

    // Update the current latitude and longitude
    gps->current_latitude = gps->current_waypoint.latitude;
    gps->current_longitude = gps->current_waypoint.longitude;
}

// Function to calculate the distance to the destination
void calculate_distance_to_destination(gps_navigation_system *gps) {
    // Calculate the difference in latitude and longitude
    double delta_latitude = gps->waypoints[gps->num_waypoints - 1].latitude - gps->current_latitude;
    double delta_longitude = gps->waypoints[gps->num_waypoints - 1].longitude - gps->current_longitude;

    // Calculate the distance using the Haversine formula
    gps->distance_to_destination = 2 * EARTH_RADIUS * asin(sqrt(pow(sin(delta_latitude / 2), 2) + cos(gps->current_latitude) * cos(gps->waypoints[gps->num_waypoints - 1].latitude) * pow(sin(delta_longitude / 2), 2)));
}

// Function to calculate the bearing to the destination
void calculate_bearing_to_destination(gps_navigation_system *gps) {
    // Calculate the difference in latitude and longitude
    double delta_latitude = gps->waypoints[gps->num_waypoints - 1].latitude - gps->current_latitude;
    double delta_longitude = gps->waypoints[gps->num_waypoints - 1].longitude - gps->current_longitude;

    // Calculate the bearing using the arctangent function
    gps->bearing_to_destination = atan2(delta_longitude, delta_latitude) * 180 / M_PI;
}

// Function to print the GPS navigation system status
void print_gps_navigation_system_status(gps_navigation_system *gps) {
    printf("Current waypoint: %.6f, %.6f\n", gps->current_latitude, gps->current_longitude);
    printf("Destination waypoint: %.6f, %.6f\n", gps->waypoints[gps->num_waypoints - 1].latitude, gps->waypoints[gps->num_waypoints - 1].longitude);
    printf("Distance to destination: %.2f km\n", gps->distance_to_destination);
    printf("Bearing to destination: %.2f degrees\n", gps->bearing_to_destination);
}

int main() {
    // Initialize the GPS navigation system
    gps_navigation_system gps;
    initialize_gps_navigation_system(&gps);

    // Add some waypoints to the GPS navigation system
    add_waypoint(&gps, 40.7127, -74.0059);
    add_waypoint(&gps, 40.7084, -74.0128);
    add_waypoint(&gps, 40.6989, -74.0150);
    add_waypoint(&gps, 40.6942, -74.0210);
    add_waypoint(&gps, 40.6911, -74.0280);

    // Set the current waypoint
    set_current_waypoint(&gps, 0);

    // Calculate the distance to the destination
    calculate_distance_to_destination(&gps);

    // Calculate the bearing to the destination
    calculate_bearing_to_destination(&gps);

    // Print the GPS navigation system status
    print_gps_navigation_system_status(&gps);

    return 0;
}