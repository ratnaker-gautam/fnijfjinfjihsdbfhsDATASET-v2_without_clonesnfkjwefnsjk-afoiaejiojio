//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DEG_TO_RAD 0.0174532925
#define RADIUS 6371
#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location current_location;
    Location destination;
    int route_found;
} GPS;

void initialize_gps(GPS *gps) {
    gps->current_location.latitude = 0;
    gps->current_location.longitude = 0;
    gps->destination.latitude = 0;
    gps->destination.longitude = 0;
    gps->route_found = 0;
}

void set_gps_location(GPS *gps, double lat, double lon) {
    gps->current_location.latitude = lat;
    gps->current_location.longitude = lon;
}

void set_destination(GPS *gps, double lat, double lon) {
    gps->destination.latitude = lat;
    gps->destination.longitude = lon;
}

double calculate_distance(Location a, Location b) {
    double dlat = b.latitude - a.latitude;
    double dlon = b.longitude - a.longitude;

    double a1 = sin(dlat / 2) * sin(dlat / 2) + cos(a.latitude * DEG_TO_RAD) * cos(b.latitude * DEG_TO_RAD) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a1), sqrt(1 - a1));

    return RADIUS * c;
}

void calculate_route(GPS *gps) {
    double distance = calculate_distance(gps->current_location, gps->destination);
    printf("Distance to destination: %.2f km\n", distance);
    gps->route_found = 1;
}

int main() {
    GPS gps;
    initialize_gps(&gps);

    set_gps_location(&gps, 37.774929, -122.419416); // San Francisco
    set_destination(&gps, 40.712776, -74.005974); // New York

    calculate_route(&gps);

    return 0;
}