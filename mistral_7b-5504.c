//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI M_PI

typedef struct {
    double lat, lon, speed, course;
} gps_t;

void randomize_gps(gps_t *gps) {
    gps->lat = fmod(2 * PI * rand() / RAND_MAX, PI / 2) - PI / 4;
    gps->lon = fmod(2 * PI * rand() / RAND_MAX, 2 * PI);
    gps->speed = 10 + rand() % 50;
    gps->course = fmod(2 * PI * rand() / RAND_MAX, 2 * PI);
}

int main(void) {
    srand(time(NULL));
    gps_t gps;

    printf("Simulated GPS Navigation System\n");
    printf("--------------------------------\n");

    randomize_gps(&gps);

    double last_lat = gps.lat;
    double last_lon = gps.lon;

    int count = 0;
    while (count < 10) {
        randomize_gps(&gps);
        double delta_lat = gps.lat - last_lat;
        double delta_lon = gps.lon - last_lon;

        double distance = sqrt(pow(delta_lat, 2) + pow(delta_lon, 2)) * 6371; // Earth radius = 6371 km
        double bearing = atan2(sin(gps.lat - last_lat) * cos(gps.course) + cos(last_lat) * sin(gps.lat) * cos(gps.course), sin(gps.course) * cos(last_lon - gps.lon) + cos(last_lat) * sin(last_lon) * cos(gps.course) - sin(last_lat) * cos(gps.lat));
        printf("Latitude: %f, Longitude: %f, Speed: %d km/h, Course: %f degrees\n", gps.lat * 180 / PI, gps.lon * 180 / PI, gps.speed, gps.course * 180 / PI);
        printf("Distance from last position: %.2f km, Bearing to last position: %.2f degrees\n", distance, bearing * 180 / PI);

        last_lat = gps.lat;
        last_lon = gps.lon;
        count++;
    }

    printf("Simulation complete.\n");

    return 0;
}