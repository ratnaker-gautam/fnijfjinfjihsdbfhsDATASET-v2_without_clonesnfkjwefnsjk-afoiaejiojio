//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// GPS Coordinates
#define EARTH_RADIUS 6371.0
#define DEG_TO_RAD (PI/180.0)

typedef struct gps_location {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double direction;
} gps_location;

void gps_init(gps_location *loc) {
    srand(time(NULL));
    loc->latitude = rand() % 90 - 45;
    loc->longitude = rand() % 180 - 90;
    loc->altitude = rand() % 1000;
    loc->speed = 0.0;
    loc->direction = rand() % 360;
}

void gps_update(gps_location *loc) {
    loc->speed += (rand() % 10) - 5;
    loc->direction += rand() % 10 - 5;
    loc->latitude += sin(loc->direction * DEG_TO_RAD) * (loc->speed / 6371.0);
    loc->longitude += cos(loc->direction * DEG_TO_RAD) * (loc->speed / 6371.0);
}

void gps_print(gps_location *loc) {
    printf("Latitude: %.2f\n", loc->latitude);
    printf("Longitude: %.2f\n", loc->longitude);
    printf("Altitude: %d meters\n", (int)loc->altitude);
    printf("Speed: %.2f m/s\n", loc->speed);
    printf("Direction: %.2f degrees\n", loc->direction);
}

int main() {
    gps_location loc;
    gps_init(&loc);

    while(1) {
        gps_update(&loc);
        gps_print(&loc);
        sleep(1);
    }

    return 0;
}