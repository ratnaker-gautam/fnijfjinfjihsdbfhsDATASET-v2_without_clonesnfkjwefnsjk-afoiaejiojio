//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    double lat;
    double lng;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS] = {
    {43.65323, -122.41942, "Golden Gate Bridge"},
    {43.03618, -122.24682, "Alcatraz Island"},
    {37.73286, -122.41942, "Hollywood Sign"},
    {34.05223, -118.24361, "Grand Canyon"}
};

int main() {
    int i, current_waypoint = 0;
    double current_lat, current_lng;
    char current_waypoint_name[20];

    // Seed the random number generator
    srand(time(NULL));

    // Initialize the current position
    current_lat = waypoints[current_waypoint].lat;
    current_lng = waypoints[current_waypoint].lng;
    strcpy(current_waypoint_name, waypoints[current_waypoint].name);

    // Simulate navigation
    for (i = 0; i < 10; i++) {
        // Get the next waypoint randomly
        current_waypoint = rand() % MAX_WAYPOINTS;

        // Update the current position
        current_lat = waypoints[current_waypoint].lat;
        current_lng = waypoints[current_waypoint].lng;
        strcpy(current_waypoint_name, waypoints[current_waypoint].name);

        // Print the current position
        printf("Current position: %.6f, %.6f - %s\n", current_lat, current_lng, current_waypoint_name);

        // Sleep for a while
        sleep(1);
    }

    return 0;
}