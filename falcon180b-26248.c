//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01
#define PI 3.14159265358979323846
#define DEG_TO_RAD 0.01745329251994329577

typedef struct {
    double lat;
    double lon;
} GPSPoint;

void gps_init(GPSPoint* gps, double lat, double lon) {
    gps->lat = lat;
    gps->lon = lon;
}

void gps_move(GPSPoint* gps, double distance, double bearing) {
    double lat1 = gps->lat * PI / 180;
    double lon1 = gps->lon * PI / 180;
    double lat2, lon2;
    double rad_distance = distance / EARTH_RADIUS;
    double rad_bearing = bearing * DEG_TO_RAD;

    lat2 = asin(sin(lat1) * cos(rad_distance) + cos(lat1) * sin(rad_distance) * cos(rad_bearing));
    lon2 = lon1 + atan2(sin(rad_bearing) * sin(rad_distance * cos(lat1)), cos(rad_distance) - sin(lat1) * sin(lat2));

    gps->lat = lat2 * 180 / PI;
    gps->lon = lon2 * 180 / PI;
}

void gps_display(GPSPoint* gps) {
    printf("Latitude: %.6f\n", gps->lat);
    printf("Longitude: %.6f\n", gps->lon);
}

int main() {
    GPSPoint gps;
    gps_init(&gps, 37.774929, -122.419416); // San Francisco
    gps_display(&gps);

    gps_move(&gps, 1000, 90); // Move 1000 meters north
    gps_display(&gps);

    gps_move(&gps, 2000, 180); // Move 2000 meters south
    gps_display(&gps);

    gps_move(&gps, 3000, 270); // Move 3000 meters west
    gps_display(&gps);

    gps_move(&gps, 4000, 0); // Move 4000 meters east
    gps_display(&gps);

    return 0;
}