//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

struct GPSData {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    time_t timestamp;
};

void initGPS(struct GPSData *gps) {
    gps->latitude = 0.0;
    gps->longitude = 0.0;
    gps->altitude = 0.0;
    gps->speed = 0.0;
    gps->heading = 0.0;
    gps->timestamp = 0;
}

void updateGPS(struct GPSData *gps, double lat, double lon, double alt, double spd, double hdg) {
    gps->latitude = lat;
    gps->longitude = lon;
    gps->altitude = alt;
    gps->speed = spd;
    gps->heading = hdg;
    gps->timestamp = time(NULL);
}

void printGPSData(struct GPSData *gps) {
    printf("Latitude: %.6f\n", gps->latitude);
    printf("Longitude: %.6f\n", gps->longitude);
    printf("Altitude: %.2f meters\n", gps->altitude);
    printf("Speed: %.2f m/s\n", gps->speed);
    printf("Heading: %.2f degrees\n", gps->heading);
    printf("Timestamp: %s\n", ctime(&gps->timestamp));
}

int main() {
    struct GPSData gps;
    initGPS(&gps);

    double lat = 37.7749;
    double lon = -122.4194;
    double alt = 0.0;
    double spd = 0.0;
    double hdg = 0.0;

    updateGPS(&gps, lat, lon, alt, spd, hdg);
    printGPSData(&gps);

    return 0;
}