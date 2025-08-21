//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define R 6371.01 // Earth's radius in km
#define G 9.81 // Acceleration due to gravity

struct point {
    double lat;
    double lon;
    double alt;
};

struct vector {
    double x;
    double y;
    double z;
};

double deg2rad(double deg) {
    return deg * (PI / 180);
}

double rad2deg(double rad) {
    return rad * (180 / PI);
}

void gps_init(struct point *pos) {
    pos->lat = 0.0;
    pos->lon = 0.0;
    pos->alt = 0.0;
}

void gps_update(struct point *pos, double dt) {
    pos->lat += 0.001 * sin(pos->lon * PI / 180);
    pos->lon += 0.001 * cos(pos->lat * PI / 180);
    pos->alt += G * dt * dt / 2;
}

void gps_read(struct point *pos) {
    printf("Latitude: %.4f\n", rad2deg(pos->lat));
    printf("Longitude: %.4f\n", rad2deg(pos->lon));
    printf("Altitude: %.2f\n", pos->alt);
}

void gps_reset(struct point *pos) {
    gps_init(pos);
}

void gps_simulate(struct point *pos, double dt) {
    gps_update(pos, dt);
}

int main() {
    srand(time(NULL));
    struct point gps_pos;
    gps_init(&gps_pos);
    while (1) {
        gps_simulate(&gps_pos, 0.1);
        gps_read(&gps_pos);
        printf("\n");
        if (gps_pos.lat > PI / 2) {
            gps_reset(&gps_pos);
        }
    }
    return 0;
}