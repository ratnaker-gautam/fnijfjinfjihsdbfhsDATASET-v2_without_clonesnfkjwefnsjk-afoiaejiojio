//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
    double alt;
    double speed;
    double course;
    time_t timestamp;
} gps_data_t;

void gps_simulator(gps_data_t *gps_data) {
    double distance = 0.0;
    double bearing = 0.0;
    double dt = 1.0; // time step in seconds

    srand(time(NULL));
    gps_data->lat = rand() % 180 - 90;
    gps_data->lon = rand() % 360 - 180;
    gps_data->alt = rand() % 1000;
    gps_data->speed = rand() % 100;
    gps_data->course = rand() % 360;
    gps_data->timestamp = time(NULL);

    while (1) {
        dt = rand() % 10 + 1; // vary time step randomly
        distance += gps_data->speed * dt;
        bearing += gps_data->course * dt;

        gps_data->lat += distance * sin(bearing * PI / 180);
        gps_data->lon += distance * cos(bearing * PI / 180);

        printf("%.6f,%.6f,%d,%.2f,%d\n",
               gps_data->lat, gps_data->lon,
               gps_data->alt, gps_data->speed,
               gps_data->course);
        fflush(stdout);

        sleep(dt);
    }
}

int main() {
    gps_data_t gps_data;
    gps_simulator(&gps_data);
    return 0;
}