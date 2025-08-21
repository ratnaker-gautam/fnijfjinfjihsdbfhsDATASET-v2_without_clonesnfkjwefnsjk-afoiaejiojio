//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the waypoint structure
typedef struct waypoint {
    double latitude;
    double longitude;
    char name[32];
} waypoint;

// Define the GPS receiver structure
typedef struct gps_receiver {
    double latitude;
    double longitude;
    double speed;
    double heading;
    int num_waypoints;
    waypoint waypoints[MAX_WAYPOINTS];
} gps_receiver;

// Create a new GPS receiver
gps_receiver *gps_new() {
    gps_receiver *gps = malloc(sizeof(gps_receiver));
    gps->latitude = 0.0;
    gps->longitude = 0.0;
    gps->speed = 0.0;
    gps->heading = 0.0;
    gps->num_waypoints = 0;
    return gps;
}

// Add a waypoint to the GPS receiver
void gps_add_waypoint(gps_receiver *gps, double latitude, double longitude, char *name) {
    if (gps->num_waypoints < MAX_WAYPOINTS) {
        gps->waypoints[gps->num_waypoints].latitude = latitude;
        gps->waypoints[gps->num_waypoints].longitude = longitude;
        strcpy(gps->waypoints[gps->num_waypoints].name, name);
        gps->num_waypoints++;
    }
}

// Calculate the distance between two waypoints
double gps_distance_between(waypoint *waypoint1, waypoint *waypoint2) {
    double delta_latitude = waypoint2->latitude - waypoint1->latitude;
    double delta_longitude = waypoint2->longitude - waypoint1->longitude;
    double a = sin(delta_latitude / 2) * sin(delta_latitude / 2) + cos(waypoint1->latitude) * cos(waypoint2->latitude) * sin(delta_longitude / 2) * sin(delta_longitude / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Simulate the movement of the GPS receiver
void gps_move(gps_receiver *gps, double speed, double heading, double time) {
    gps->latitude += speed * time * cos(heading * M_PI / 180) / 3600;
    gps->longitude += speed * time * sin(heading * M_PI / 180) / 3600 / cos(gps->latitude * M_PI / 180);
}

// Print the current position of the GPS receiver
void gps_print_position(gps_receiver *gps) {
    printf("Current position: %.6f, %.6f\n", gps->latitude, gps->longitude);
}

// Print the list of waypoints
void gps_print_waypoints(gps_receiver *gps) {
    for (int i = 0; i < gps->num_waypoints; i++) {
        printf("%s: %.6f, %.6f\n", gps->waypoints[i].name, gps->waypoints[i].latitude, gps->waypoints[i].longitude);
    }
}

// Main function
int main() {
    // Create a new GPS receiver
    gps_receiver *gps = gps_new();

    // Add some waypoints to the GPS receiver
    gps_add_waypoint(gps, 37.774929, -122.419418, "San Francisco");
    gps_add_waypoint(gps, 37.332331, -122.031219, "Mountain View");
    gps_add_waypoint(gps, 37.422408, -122.084067, "Palo Alto");

    // Simulate the movement of the GPS receiver
    gps_move(gps, 50, 90, 60);

    // Print the current position of the GPS receiver
    gps_print_position(gps);

    // Print the list of waypoints
    gps_print_waypoints(gps);

    return 0;
}