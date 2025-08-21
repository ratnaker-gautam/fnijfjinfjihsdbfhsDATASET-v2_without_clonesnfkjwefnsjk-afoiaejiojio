//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

typedef struct {
    double latitude;
    double longitude;
} GPSPoint;

void initGPS(GPSPoint *gps) {
    gps->latitude = rand() % 90 - 45;
    gps->longitude = rand() % 180 - 90;
}

void moveGPS(GPSPoint *gps, double distance) {
    double bearing = rand() % 360;
    double lat_dist = distance / EARTH_RADIUS;
    double lon_dist = lat_dist * cos(gps->latitude * PI / 180);
    gps->latitude += lat_dist * sin(bearing * PI / 180);
    gps->longitude += lon_dist * sin(bearing * PI / 180);
}

void printGPS(GPSPoint gps) {
    double lat_rad = gps.latitude * PI / 180;
    double lon_rad = gps.longitude * PI / 180;
    double lat_cos = cos(lat_rad);
    double lat_sin = sin(lat_rad);
    double lon_cos = cos(lon_rad);
    double lon_sin = sin(lon_rad);
    double x = EARTH_RADIUS * lon_cos;
    double y = EARTH_RADIUS * lat_sin;
    double z = EARTH_RADIUS * lon_sin * lat_cos;
    printf("GPS coordinates: (%.2f, %.2f, %.2f)\n", x, y, z);
}

int main() {
    srand(time(NULL));
    GPSPoint gps;
    initGPS(&gps);
    while (1) {
        printf("Current GPS coordinates:\n");
        printGPS(gps);
        moveGPS(&gps, rand() % 1000 + 1);
        sleep(1);
    }
    return 0;
}