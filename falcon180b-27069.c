//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

void update_gps(GPSData *gps) {
    double delta_lat = 0.01;
    double delta_lon = 0.01;
    double delta_alt = 0.1;
    double delta_spd = 0.1;
    double delta_hdg = 0.1;

    gps->latitude += delta_lat;
    gps->longitude += delta_lon;
    gps->altitude += delta_alt;
    gps->speed += delta_spd;
    gps->heading += delta_hdg;
}

void print_gps(GPSData *gps) {
    printf("Latitude: %.6f\n", gps->latitude);
    printf("Longitude: %.6f\n", gps->longitude);
    printf("Altitude: %.2f\n", gps->altitude);
    printf("Speed: %.2f\n", gps->speed);
    printf("Heading: %.2f\n", gps->heading);
}

int main() {
    GPSData gps;
    srand(time(NULL));
    gps.latitude = rand() % 180 - 90;
    gps.longitude = rand() % 360 - 180;
    gps.altitude = rand() % 1000;
    gps.speed = rand() % 100;
    gps.heading = rand() % 360;

    while (1) {
        update_gps(&gps);
        print_gps(&gps);
        sleep(1);
    }

    return 0;
}