//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371 // in kilometers

// GPS coordinates
struct gps_coord {
    double latitude;
    double longitude;
};

// GPS functions
void gps_init(struct gps_coord *coord) {
    coord->latitude = 0;
    coord->longitude = 0;
}

void gps_update(struct gps_coord *coord, double lat_delta, double lon_delta) {
    coord->latitude += lat_delta;
    coord->longitude += lon_delta;
}

double gps_distance(struct gps_coord coord1, struct gps_coord coord2) {
    double d_lat = coord2.latitude - coord1.latitude;
    double d_lon = coord2.longitude - coord1.longitude;

    double a = sin(d_lat / 2) * sin(d_lat / 2) + cos(coord1.latitude) * cos(coord2.latitude) * sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

// Map functions
void map_init() {
    // initialize map data
}

void map_update(struct gps_coord coord) {
    // update map with new GPS coordinates
}

int main() {
    struct gps_coord gps_coord;
    gps_init(&gps_coord);

    map_init();

    while (1) {
        // simulate GPS updates
        gps_update(&gps_coord, 0.001, 0.001);

        // update map
        map_update(gps_coord);

        // print current position and distance traveled
        printf("Current position: %.6f, %.6f\n", gps_coord.latitude, gps_coord.longitude);
        printf("Distance traveled: %.2f km\n", gps_distance(gps_coord, gps_coord));

        // pause for 1 second
        usleep(1000000);
    }

    return 0;
}