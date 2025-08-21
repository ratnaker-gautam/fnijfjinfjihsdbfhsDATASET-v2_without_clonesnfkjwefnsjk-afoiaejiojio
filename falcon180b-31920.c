//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD(x) ((x) * PI / 180.0)
#define RAD_TO_DEG(x) ((x) * 180.0 / PI)
#define EARTH_RADIUS 6371.0

typedef struct {
    double lat;
    double lon;
    double alt;
} gps_data;

void init_gps(gps_data* gps) {
    gps->lat = 37.7749;
    gps->lon = -122.4194;
    gps->alt = 0.0;
}

void print_gps(gps_data* gps) {
    printf("Latitude: %.6f\n", gps->lat);
    printf("Longitude: %.6f\n", gps->lon);
    printf("Altitude: %.2f meters\n", gps->alt);
}

void simulate_gps(gps_data* gps, double dt) {
    double v = 1.0; // velocity in m/s
    double heading = 90.0; // initial heading in degrees
    double turn_rate = 0.1; // turn rate in degrees per second

    while (1) {
        double dx = v * cos(DEG_TO_RAD(heading)) * dt;
        double dy = v * sin(DEG_TO_RAD(heading)) * dt;

        gps->lat += dy;
        gps->lon += dx;

        if (gps->lat > 90.0) {
            gps->lat = 90.0;
        } else if (gps->lat < -90.0) {
            gps->lat = -90.0;
        }

        if (gps->lon > 180.0) {
            gps->lon -= 360.0;
        } else if (gps->lon < -180.0) {
            gps->lon += 360.0;
        }

        heading += turn_rate * dt;
        if (heading > 360.0) {
            heading -= 360.0;
        } else if (heading < 0.0) {
            heading += 360.0;
        }

        print_gps(gps);
        usleep(100000); // sleep for 100ms
    }
}

int main() {
    srand(time(NULL));

    gps_data gps;
    init_gps(&gps);

    simulate_gps(&gps, 0.1); // simulate GPS with 0.1s time step

    return 0;
}