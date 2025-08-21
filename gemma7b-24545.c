//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WAYPOINTS 10

typedef struct waypoint {
    double lat;
    double lng;
    char name[20];
} waypoint;

waypoint waypoints[MAX_WAYPOINTS] = {
    {37.733, -122.419, "Golden Gate Bridge"},
    {37.712, -122.403, "Alcatraz Island"},
    {37.702, -122.388, "Fisherman's Wharf"},
    {37.692, -122.368, "Golden Gate Park"},
    {37.681, -122.346, "The Palace of Fine Arts"},
    {37.662, -122.321, "Crissy Field"},
    {37.641, -122.293, "Twin Peaks"},
    {37.621, -122.258, "Sausalito"},
    {37.601, -122.221, "Mill Valley"},
    {37.581, -122.184, "Mount Tamalpais"}
};

int main() {
    int current_waypoint = 0;
    double current_lat = waypoints[current_waypoint].lat;
    double current_lng = waypoints[current_waypoint].lng;

    time_t t = time(NULL);
    srand(t);

    // Simulate GPS signal noise
    double noise = (double)rand() / RAND_MAX;

    // Update current position with noise
    current_lat += noise;
    current_lng += noise;

    // Display current position
    printf("Current position: %.6f, %.6f\n", current_lat, current_lng);

    // Calculate distance to next waypoint
    double distance = sqrt(pow(waypoints[current_waypoint + 1].lat - current_lat, 2) + pow(waypoints[current_waypoint + 1].lng - current_lng, 2));

    // Display distance to next waypoint
    printf("Distance to next waypoint: %.2f miles\n", distance);

    // Display direction to next waypoint
    double bearing = atan2(waypoints[current_waypoint + 1].lng - current_lng, waypoints[current_waypoint + 1].lat - current_lat) * 180 / M_PI;

    // Display direction to next waypoint
    printf("Direction to next waypoint: %.2f degrees\n", bearing);

    return 0;
}