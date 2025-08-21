//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the latitude and longitude of the starting point
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

struct Point {
    double lat;
    double lon;
};

double distance(struct Point p1, struct Point p2) {
    double dLat = p2.lat - p1.lat;
    double dLon = p2.lon - p1.lon;

    double a = pow(sin(dLat / 2), 2) + cos(p1.lat * PI / 180) * cos(p2.lat * PI / 180) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

void get_direction(struct Point p1, struct Point p2, double *bearing) {
    double dLat = p2.lat - p1.lat;
    double dLon = p2.lon - p1.lon;

    double y = sin(dLon) * cos(p2.lat);
    double x = cos(p1.lat) * sin(p2.lat) - sin(p1.lat) * cos(p2.lat) * cos(dLon);

    double bearing_rad = atan2(y, x);

    *bearing = bearing_rad * 180 / PI;
}

int main() {
    struct Point start_point;
    start_point.lat = START_LAT;
    start_point.lon = START_LON;

    struct Point dest_point;
    dest_point.lat = DEST_LAT;
    dest_point.lon = DEST_LON;

    double distance_meters;
    double bearing_degrees;

    distance_meters = distance(start_point, dest_point);
    get_direction(start_point, dest_point, &bearing_degrees);

    printf("Distance between San Francisco and New York City: %.2f meters\n", distance_meters);
    printf("Bearing from San Francisco to New York City: %.2f degrees\n", bearing_degrees);

    return 0;
}