//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01   // Earth's radius in kilometers
#define DEG2RAD (M_PI / 180.0) // Conversion factor from degrees to radians

typedef struct {
    double latitude;
    double longitude;
} Coordinates;

// Calculate the distance between two coordinates using the Haversine formula
double calculate_distance(Coordinates coord1, Coordinates coord2) {
    double dLat = (coord2.latitude - coord1.latitude) * DEG2RAD;
    double dLon = (coord2.longitude - coord1.longitude) * DEG2RAD;

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(coord1.latitude * DEG2RAD) * cos(coord2.latitude * DEG2RAD) *
               sin(dLon / 2) * sin(dLon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Simulate GPS navigation
void simulate_gps(Coordinates start_coord, Coordinates end_coord, int num_waypoints) {
    double total_distance = calculate_distance(start_coord, end_coord);
    double waypoint_distance = total_distance / num_waypoints;

    // Create an array to store the waypoints
    Coordinates waypoints[num_waypoints + 1];
    waypoints[0] = start_coord;
    waypoints[num_waypoints] = end_coord;

    // Calculate the intermediate waypoints
    for (int i = 1; i < num_waypoints; i++) {
        double distance_to_waypoint = i * waypoint_distance;

        // Calculate the bearing from the starting point to the waypoint
        double bearing = atan2(end_coord.latitude - start_coord.latitude,
                                end_coord.longitude - start_coord.longitude);

        // Calculate the latitude and longitude of the waypoint
        waypoints[i].latitude = asin(sin(start_coord.latitude * DEG2RAD) *
                                         cos(distance_to_waypoint / EARTH_RADIUS) +
                                         cos(start_coord.latitude * DEG2RAD) *
                                         sin(distance_to_waypoint / EARTH_RADIUS) *
                                         cos(bearing));

        waypoints[i].longitude = start_coord.longitude + atan2(sin(bearing) *
                                                            sin(distance_to_waypoint / EARTH_RADIUS) *
                                                            cos(start_coord.latitude * DEG2RAD),
                                                            cos(distance_to_waypoint / EARTH_RADIUS) -
                                                            sin(start_coord.latitude * DEG2RAD) *
                                                            sin(waypoints[i].latitude));

        // Convert the latitude and longitude back to degrees
        waypoints[i].latitude = waypoints[i].latitude * 180.0 / M_PI;
        waypoints[i].longitude = waypoints[i].longitude * 180.0 / M_PI;
    }

    // Print the waypoints
    for (int i = 0; i <= num_waypoints; i++) {
        printf("Waypoint %d: (%.6f, %.6f)\n", i, waypoints[i].latitude, waypoints[i].longitude);
    }
}

int main() {
    // Define the starting and ending coordinates of the navigation
    Coordinates start_coord = {37.3861, -122.0839}; // San Francisco
    Coordinates end_coord = {34.0522, -118.2437};   // Los Angeles

    // Number of waypoints to generate
    int num_waypoints = 10;

    // Simulate the GPS navigation
    simulate_gps(start_coord, end_coord, num_waypoints);

    return 0;
}