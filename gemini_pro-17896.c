//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the waypoint structure
typedef struct waypoint {
    double latitude;
    double longitude;
    char name[32];
} waypoint_t;

// Define the GPS navigation system structure
typedef struct gps_navigation_system {
    waypoint_t waypoints[MAX_WAYPOINTS];
    int num_waypoints;
    waypoint_t current_waypoint;
    waypoint_t destination_waypoint;
    double distance_to_destination;
    double bearing_to_destination;
} gps_navigation_system_t;

// Create a new GPS navigation system
gps_navigation_system_t *gps_navigation_system_new() {
    gps_navigation_system_t *gps = malloc(sizeof(gps_navigation_system_t));
    if (gps == NULL) {
        return NULL;
    }

    gps->num_waypoints = 0;
    gps->current_waypoint.latitude = 0.0;
    gps->current_waypoint.longitude = 0.0;
    gps->destination_waypoint.latitude = 0.0;
    gps->destination_waypoint.longitude = 0.0;
    gps->distance_to_destination = 0.0;
    gps->bearing_to_destination = 0.0;

    return gps;
}

// Free the memory allocated for the GPS navigation system
void gps_navigation_system_free(gps_navigation_system_t *gps) {
    free(gps);
}

// Add a waypoint to the GPS navigation system
int gps_navigation_system_add_waypoint(gps_navigation_system_t *gps, waypoint_t waypoint) {
    if (gps->num_waypoints >= MAX_WAYPOINTS) {
        return -1;
    }

    gps->waypoints[gps->num_waypoints] = waypoint;
    gps->num_waypoints++;

    return 0;
}

// Set the current waypoint of the GPS navigation system
int gps_navigation_system_set_current_waypoint(gps_navigation_system_t *gps, waypoint_t waypoint) {
    gps->current_waypoint = waypoint;

    return 0;
}

// Set the destination waypoint of the GPS navigation system
int gps_navigation_system_set_destination_waypoint(gps_navigation_system_t *gps, waypoint_t waypoint) {
    gps->destination_waypoint = waypoint;

    return 0;
}

// Calculate the distance to the destination waypoint
double gps_navigation_system_calculate_distance_to_destination(gps_navigation_system_t *gps) {
    double lat1 = gps->current_waypoint.latitude;
    double lon1 = gps->current_waypoint.longitude;
    double lat2 = gps->destination_waypoint.latitude;
    double lon2 = gps->destination_waypoint.longitude;

    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double radius = 6371.01; // Earth's radius in kilometers

    return radius * c;
}

// Calculate the bearing to the destination waypoint
double gps_navigation_system_calculate_bearing_to_destination(gps_navigation_system_t *gps) {
    double lat1 = gps->current_waypoint.latitude;
    double lon1 = gps->current_waypoint.longitude;
    double lat2 = gps->destination_waypoint.latitude;
    double lon2 = gps->destination_waypoint.longitude;

    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double y = sin(dLon) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dLon);

    double bearing = atan2(y, x) * 180.0 / M_PI;

    return bearing;
}

// Update the GPS navigation system
int gps_navigation_system_update(gps_navigation_system_t *gps) {
    gps->distance_to_destination = gps_navigation_system_calculate_distance_to_destination(gps);
    gps->bearing_to_destination = gps_navigation_system_calculate_bearing_to_destination(gps);

    return 0;
}

// Print the GPS navigation system state
void gps_navigation_system_print_state(gps_navigation_system_t *gps) {
    printf("Current waypoint: %.6f, %.6f\n", gps->current_waypoint.latitude, gps->current_waypoint.longitude);
    printf("Destination waypoint: %.6f, %.6f\n", gps->destination_waypoint.latitude, gps->destination_waypoint.longitude);
    printf("Distance to destination: %.2f kilometers\n", gps->distance_to_destination);
    printf("Bearing to destination: %.2f degrees\n", gps->bearing_to_destination);
}

// Main function
int main() {
    // Create a new GPS navigation system
    gps_navigation_system_t *gps = gps_navigation_system_new();

    // Add some waypoints to the GPS navigation system
    waypoint_t waypoint1;
    waypoint1.latitude = 40.75;
    waypoint1.longitude = -73.98;
    strcpy(waypoint1.name, "New York City");
    gps_navigation_system_add_waypoint(gps, waypoint1);

    waypoint_t waypoint2;
    waypoint2.latitude = 37.78;
    waypoint2.longitude = -122.41;
    strcpy(waypoint2.name, "San Francisco");
    gps_navigation_system_add_waypoint(gps, waypoint2);

    waypoint_t waypoint3;
    waypoint3.latitude = 34.05;
    waypoint3.longitude = -118.24;
    strcpy(waypoint3.name, "Los Angeles");
    gps_navigation_system_add_waypoint(gps, waypoint3);

    // Set the current waypoint and destination waypoint
    waypoint_t current_waypoint;
    current_waypoint.latitude = 40.75;
    current_waypoint.longitude = -73.98;
    gps_navigation_system_set_current_waypoint(gps, current_waypoint);

    waypoint_t destination_waypoint;
    destination_waypoint.latitude = 37.78;
    destination_waypoint.longitude = -122.41;
    gps_navigation_system_set_destination_waypoint(gps, destination_waypoint);

    // Update the GPS navigation system
    gps_navigation_system_update(gps);

    // Print the GPS navigation system state
    gps_navigation_system_print_state(gps);

    // Free the memory allocated for the GPS navigation system
    gps_navigation_system_free(gps);

    return 0;
}