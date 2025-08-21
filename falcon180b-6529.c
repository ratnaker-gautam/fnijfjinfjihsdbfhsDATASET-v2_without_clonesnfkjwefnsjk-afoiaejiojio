//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
    double alt;
} gps_data;

typedef struct {
    double lat;
    double lon;
} waypoint;

void init_gps() {
    srand(time(NULL));
}

void simulate_gps(gps_data *gps) {
    double lat_rad = gps->lat * PI / 180.0;
    double lon_rad = gps->lon * PI / 180.0;

    double delta_lat = rand() % 100 * (2 * 1e-6) - 1e-6;
    double delta_lon = rand() % 100 * (2 * 1e-6) - 1e-6;

    lat_rad += delta_lat;
    lon_rad += delta_lon;

    gps->lat = lat_rad * 180.0 / PI;
    gps->lon = lon_rad * 180.0 / PI;
}

int main() {
    init_gps();

    gps_data gps;
    gps.lat = 37.7749;
    gps.lon = -122.4194;

    waypoint destination;
    destination.lat = 37.7749;
    destination.lon = -122.4194;

    while (gps.lat!= destination.lat || gps.lon!= destination.lon) {
        simulate_gps(&gps);
        printf("Current location: %.6f, %.6f\n", gps.lat, gps.lon);
    }

    printf("Arrived at destination: %.6f, %.6f\n", destination.lat, destination.lon);

    return 0;
}