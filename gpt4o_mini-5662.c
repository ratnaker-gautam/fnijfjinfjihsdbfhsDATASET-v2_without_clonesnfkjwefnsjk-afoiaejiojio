//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_POINTS 100
#define PI 3.14159265

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location points[MAX_POINTS];
    int point_count;
} Route;

typedef struct {
    double current_latitude;
    double current_longitude;
    double destination_latitude;
    double destination_longitude;
    double distance_to_destination;
} GPS;

double calculate_distance(Location a, Location b) {
    double lat_diff = (b.latitude - a.latitude) * PI / 180.0;
    double lon_diff = (b.longitude - a.longitude) * PI / 180.0;

    double a_val = sin(lat_diff / 2) * sin(lat_diff / 2) +
                   cos(a.latitude * PI / 180.0) * cos(b.latitude * PI / 180.0) *
                   sin(lon_diff / 2) * sin(lon_diff / 2);
    double c = 2 * atan2(sqrt(a_val), sqrt(1 - a_val));
    double radius_of_earth = 6371.0; // Earth's radius in kilometers

    return radius_of_earth * c; // Distance in kilometers
}

void initialize_route(Route *route) {
    route->point_count = 0;
}

void add_point(Route *route, double latitude, double longitude) {
    if (route->point_count < MAX_POINTS) {
        route->points[route->point_count].latitude = latitude;
        route->points[route->point_count].longitude = longitude;
        route->point_count++;
    } else {
        printf("Route is full, cannot add more points\n");
    }
}

void initialize_gps(GPS *gps, double lat, double lon) {
    gps->current_latitude = lat;
    gps->current_longitude = lon;
}

void set_destination(GPS *gps, double lat, double lon) {
    gps->destination_latitude = lat;
    gps->destination_longitude = lon;
    gps->distance_to_destination = calculate_distance(
        (Location){gps->current_latitude, gps->current_longitude},
        (Location){lat, lon});
}

void update_position(GPS *gps, double lat, double lon) {
    gps->current_latitude = lat;
    gps->current_longitude = lon;
    gps->distance_to_destination = calculate_distance(
        (Location){gps->current_latitude, gps->current_longitude},
        (Location){gps->destination_latitude, gps->destination_longitude});
}

void display_gps_info(GPS *gps) {
    printf("Current Position: (%lf, %lf)\n", gps->current_latitude, gps->current_longitude);
    printf("Destination: (%lf, %lf)\n", gps->destination_latitude, gps->destination_longitude);
    printf("Distance to Destination: %lf km\n", gps->distance_to_destination);
}

void display_route(Route *route) {
    for (int i = 0; i < route->point_count; i++) {
        printf("Point %d: (%lf, %lf)\n", 
            i + 1, 
            route->points[i].latitude, 
            route->points[i].longitude);
    }
}

int main() {
    Route my_route;
    GPS my_gps;

    initialize_route(&my_route);
    add_point(&my_route, 34.0522, -118.2437); // Los Angeles
    add_point(&my_route, 36.1699, -115.1398); // Las Vegas
    add_point(&my_route, 37.7749, -122.4194); // San Francisco

    printf("My Route:\n");
    display_route(&my_route);

    initialize_gps(&my_gps, 34.0522, -118.2437); // Start at Los Angeles
    set_destination(&my_gps, 37.7749, -122.4194); // Destination: San Francisco

    printf("\nGPS Information:\n");
    display_gps_info(&my_gps);

    // Simulating updates to GPS position
    update_position(&my_gps, 35.0, -119.0); // Simulate moving towards destination

    printf("\nUpdated GPS Information:\n");
    display_gps_info(&my_gps);

    return 0;
}