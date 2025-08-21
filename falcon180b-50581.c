//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535897932384626

// GPS coordinates
struct gps_coordinate {
    double latitude;
    double longitude;
};

// GPS helper functions
double deg2rad(double deg) {
    return deg * (PI / 180.0);
}

double rad2deg(double rad) {
    return rad * (180.0 / PI);
}

double distance(struct gps_coordinate *p1, struct gps_coordinate *p2) {
    double dlat = p2->latitude - p1->latitude;
    double dlon = p2->longitude - p1->longitude;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(deg2rad(p1->latitude)) * cos(deg2rad(p2->latitude)) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371 * c; // earth's radius in kilometers
}

// GPS simulation
int main() {
    struct gps_coordinate my_location;
    struct gps_coordinate destination;

    // Set my location
    my_location.latitude = 37.7749;
    my_location.longitude = -122.4194;

    // Set destination
    destination.latitude = 40.7128;
    destination.longitude = -74.0060;

    // Calculate distance between my location and destination
    double distance_between_locations = distance(&my_location, &destination);

    // Calculate travel time based on distance and average speed
    double travel_time = distance_between_locations / 100; // assuming average speed of 100 km/h

    printf("The distance between my location and destination is %.2f km.\n", distance_between_locations);
    printf("It would take approximately %.2f hours to travel between the two locations.\n", travel_time);

    return 0;
}