//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define EARTH_RADIUS 6371000 // meters

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate end;
    double distance;
    double bearing;
} Route;

// Calculate the distance between two coordinates in meters
double calculate_distance(Coordinate start, Coordinate end) {
    double start_lat_rad = start.latitude * (M_PI / 180);
    double start_lon_rad = start.longitude * (M_PI / 180);
    double end_lat_rad = end.latitude * (M_PI / 180);
    double end_lon_rad = end.longitude * (M_PI / 180);

    double delta_lat = end_lat_rad - start_lat_rad;
    double delta_lon = end_lon_rad - start_lon_rad;

    double a = sin(delta_lat / 2) * sin(delta_lat / 2) +
            cos(start_lat_rad) * cos(end_lat_rad) *
            sin(delta_lon / 2) * sin(delta_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

// Calculate the bearing between two coordinates in degrees
double calculate_bearing(Coordinate start, Coordinate end) {
    double start_lat_rad = start.latitude * (M_PI / 180);
    double start_lon_rad = start.longitude * (M_PI / 180);
    double end_lat_rad = end.latitude * (M_PI / 180);
    double end_lon_rad = end.longitude * (M_PI / 180);

    double delta_lon = end_lon_rad - start_lon_rad;

    double y = sin(delta_lon) * cos(end_lat_rad);
    double x = cos(start_lat_rad) * sin(end_lat_rad) -
            sin(start_lat_rad) * cos(end_lat_rad) * cos(delta_lon);

    return atan2(y, x) * (180 / M_PI);
}

// Create a route from a start coordinate to an end coordinate
Route create_route(Coordinate start, Coordinate end) {
    Route route;
    route.start = start;
    route.end = end;
    route.distance = calculate_distance(start, end);
    route.bearing = calculate_bearing(start, end);

    return route;
}

// Simulate GPS navigation along a route
void simulate_navigation(Route route) {
    // Initialize the current position to the start of the route
    Coordinate current_position = route.start;

    // Simulate movement along the route by updating the current position based on the route's bearing and distance
    for (int i = 0; i < 100; i++) {
        double distance_to_travel = route.distance / 100;
        double bearing_rad = route.bearing * (M_PI / 180);

        current_position.latitude += distance_to_travel * cos(bearing_rad) / EARTH_RADIUS;
        current_position.longitude += distance_to_travel * sin(bearing_rad) / EARTH_RADIUS;

        // Print the current position
        printf("Current position: (%f, %f)\n", current_position.latitude, current_position.longitude);
    }
}

int main() {
    // Define the start and end coordinates of the route
    Coordinate start = {37.774929, -122.419418};
    Coordinate end = {37.786927, -122.397029};

    // Create the route
    Route route = create_route(start, end);

    // Simulate navigation along the route
    simulate_navigation(route);

    return 0;
}