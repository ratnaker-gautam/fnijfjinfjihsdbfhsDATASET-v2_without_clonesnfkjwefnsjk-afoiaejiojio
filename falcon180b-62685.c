//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double latitude;
    double longitude;
    double speed;
    double heading;
} GPSData;

void GPS_Init(GPSData* gps) {
    gps->latitude = 0.0;
    gps->longitude = 0.0;
    gps->speed = 0.0;
    gps->heading = 0.0;
}

void GPS_Update(GPSData* gps, double lat, double lon, double spd, double hdg) {
    gps->latitude = lat;
    gps->longitude = lon;
    gps->speed = spd;
    gps->heading = hdg;
}

void GPS_Print(GPSData* gps) {
    printf("Latitude: %.6f\n", gps->latitude);
    printf("Longitude: %.6f\n", gps->longitude);
    printf("Speed: %.2f km/h\n", gps->speed * 3.6);
    printf("Heading: %.2f degrees\n", gps->heading);
}

int main() {
    GPSData gps;
    GPS_Init(&gps);

    srand(time(NULL));

    while (1) {
        double lat = rand() % 180 - 90;
        double lon = rand() % 360 - 180;
        double spd = rand() % 101;
        double hdg = rand() % 361;

        GPS_Update(&gps, lat, lon, spd, hdg);
        GPS_Print(&gps);

        sleep(1);
    }

    return 0;
}