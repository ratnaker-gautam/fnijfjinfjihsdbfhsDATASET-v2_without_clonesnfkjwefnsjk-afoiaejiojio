//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the latitude and longitude of the starting point
#define START_LAT 40.7128
#define START_LON -74.0060

// Define the latitude and longitude of the destination
#define DEST_LAT 37.7749
#define DEST_LON -122.4194

// Define the radius of the earth in kilometers
#define EARTH_RADIUS 6371.01

struct Point {
    double lat;
    double lon;
};

double distance(struct Point p1, struct Point p2) {
    double deltaLat = p2.lat - p1.lat;
    double deltaLon = p2.lon - p1.lon;

    double a =
        sin(deltaLat / 2) * sin(deltaLat / 2) +
        cos(p1.lat) * cos(p2.lat) *
        sin(deltaLon / 2) * sin(deltaLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

void print_point(struct Point p) {
    printf("%.6f, %.6f\n", p.lat, p.lon);
}

int main() {
    srand(time(NULL));

    // Generate a random route between the starting point and the destination
    int num_points = rand() % 10 + 2;
    struct Point route[num_points];
    route[0].lat = START_LAT;
    route[0].lon = START_LON;
    route[num_points - 1].lat = DEST_LAT;
    route[num_points - 1].lon = DEST_LON;

    for (int i = 1; i < num_points - 1; i++) {
        double bearing = rand() % 360;
        double distance = rand() % 1000 + 1;

        route[i].lat =
            START_LAT + distance * sin(bearing * PI / 180) / EARTH_RADIUS;
        route[i].lon =
            START_LON + distance * cos(bearing * PI / 180) / EARTH_RADIUS;
    }

    // Print the route
    printf("Route:\n");
    for (int i = 0; i < num_points; i++) {
        print_point(route[i]);
    }

    // Calculate the total distance of the route
    double total_distance = 0;
    for (int i = 1; i < num_points; i++) {
        total_distance += distance(route[i - 1], route[i]);
    }

    printf("\nTotal distance: %.2f km\n", total_distance);

    return 0;
}