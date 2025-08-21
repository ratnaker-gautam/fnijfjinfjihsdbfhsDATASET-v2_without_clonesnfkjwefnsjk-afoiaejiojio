//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

// struct to hold GPS coordinates
typedef struct {
    double latitude;
    double longitude;
} gps_coord;

// function to calculate distance between two GPS coordinates
double calculate_distance(gps_coord coord1, gps_coord coord2) {
    double dlat, dlon;
    double a, c, distance;

    dlat = coord2.latitude - coord1.latitude;
    dlon = coord2.longitude - coord1.longitude;

    a = sin(dlat/2) * sin(dlat/2) + cos(coord1.latitude) * cos(coord2.latitude) * sin(dlon/2) * sin(dlon/2);
    c = 2 * atan2(sqrt(a), sqrt(1-a));
    distance = EARTH_RADIUS * c;

    return distance;
}

// function to convert decimal degrees to radians
double deg2rad(double deg) {
    return deg * (PI/180);
}

int main() {
    // initialize GPS coordinates
    gps_coord current_location, destination;
    current_location.latitude = 37.7749;
    current_location.longitude = -122.4194;
    destination.latitude = 40.7128;
    destination.longitude = -74.0060;

    // calculate distance between current location and destination
    double distance = calculate_distance(current_location, destination);

    // calculate bearing (direction) from current location to destination
    double dlat = deg2rad(destination.latitude - current_location.latitude);
    double dlon = deg2rad(destination.longitude - current_location.longitude);
    double y = sin(dlon) * cos(current_location.latitude);
    double x = cos(current_location.latitude) * sin(dlat) - sin(current_location.latitude) * cos(dlat) * cos(dlon);
    double bearing = atan2(y, x);

    // convert bearing from radians to degrees
    bearing = bearing * (180/PI);

    // print results
    printf("Distance from current location to destination: %.2f km\n", distance);
    printf("Bearing (direction) from current location to destination: %.2f degrees\n", bearing);

    return 0;
}