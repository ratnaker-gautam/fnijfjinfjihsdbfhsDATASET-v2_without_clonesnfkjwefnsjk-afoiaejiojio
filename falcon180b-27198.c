//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
} GPS;

void init_gps(GPS* gps) {
    gps->lat = rand() % 180 - 90;
    gps->lon = rand() % 360 - 180;
}

void move_gps(GPS* gps, double distance, double bearing) {
    double lat_rad = gps->lat * PI / 180;
    double lon_rad = gps->lon * PI / 180;
    double d_lat = distance * sin(bearing * PI / 180);
    double d_lon = distance * cos(bearing * PI / 180);
    gps->lat = lat_rad + d_lat;
    gps->lon = lon_rad + d_lon;
}

void print_gps(GPS* gps) {
    double lat_deg = gps->lat * 180 / PI;
    double lon_deg = gps->lon * 180 / PI;
    printf("Latitude: %.6f\n", lat_deg);
    printf("Longitude: %.6f\n", lon_deg);
}

int main() {
    srand(time(NULL));
    GPS gps;
    init_gps(&gps);
    printf("Initial position:\n");
    print_gps(&gps);

    move_gps(&gps, 100, 45);
    printf("Moved 100 meters at 45 degrees:\n");
    print_gps(&gps);

    move_gps(&gps, 200, 90);
    printf("Moved 200 meters at 90 degrees:\n");
    print_gps(&gps);

    move_gps(&gps, 300, 135);
    printf("Moved 300 meters at 135 degrees:\n");
    print_gps(&gps);

    return 0;
}