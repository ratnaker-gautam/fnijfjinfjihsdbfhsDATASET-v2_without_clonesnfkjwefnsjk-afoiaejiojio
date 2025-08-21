//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: accurate
#include <stdio.h>
#include <math.h>

#define LAT_WIDTH 6
#define LAT_HEIGHT 6
#define LON_WIDTH 6
#define LON_HEIGHT 6

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point lat;
    Point lon;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate destination;
} Location;

Location gps_location;

int main() {
    int lat_distance = 0;
    int lon_distance = 0;

    // Calculate the distance between two points in latitude and longitude
    for (int i = 0; i < LAT_HEIGHT; i++) {
        for (int j = 0; j < LAT_WIDTH; j++) {
            lat_distance += sqrt(pow(gps_location.start.lat.x - gps_location.destination.lat.x, 2) + pow(gps_location.start.lat.y - gps_location.destination.lat.y, 2));
            lat_distance += sqrt(pow(gps_location.start.lon.x - gps_location.destination.lon.x, 2) + pow(gps_location.start.lon.y - gps_location.destination.lon.y, 2));
        }
    }

    // Calculate the distance between two points in latitude and longitude
    for (int i = 0; i < LON_HEIGHT; i++) {
        for (int j = 0; j < LON_WIDTH; j++) {
            lon_distance += sqrt(pow(gps_location.start.lat.x - gps_location.destination.lat.x, 2) + pow(gps_location.start.lat.y - gps_location.destination.lat.y, 2));
            lon_distance += sqrt(pow(gps_location.start.lon.x - gps_location.destination.lon.x, 2) + pow(gps_location.start.lon.y - gps_location.destination.lon.y, 2));
        }
    }

    // Calculate the total distance
    int total_distance = lat_distance + lon_distance;

    printf("Total distance: %d\n", total_distance);

    return 0;
}