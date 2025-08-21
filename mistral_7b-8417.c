//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define GPS_UPDATE_RATE 1000 // Hz

typedef struct {
    double latitude, longitude;
    double speed, heading;
    time_t timestamp;
} gps_point_t;

gps_point_t points[MAX_POINTS];
int current_point = 0;

void update_gps(double latitude, double longitude, double speed, double heading) {
    points[current_point++] = (gps_point_t) {
        .latitude = latitude,
        .longitude = longitude,
        .speed = speed,
        .heading = heading,
        .timestamp = time(NULL)
    };

    if (current_point >= MAX_POINTS) {
        current_point--; // Overwrite oldest point
    }
}

void print_route(void) {
    printf("Route:\n");
    for (int i = 0; i < current_point; i++) {
        double distance = sqrt(pow(points[i].latitude - points[i+1].latitude, 2) + pow(points[i].longitude - points[i+1].longitude, 2));
        printf("%d. (%lf, %lf) %s %lf m\n", i+1, points[i].latitude, points[i].longitude, (i < current_point-1) ? "->" : "", distance);
    }
}

int main() {
    srand(time(NULL));

    printf("Simulation started...\n");

    while (1) {
        double latitude = (double) rand() / RAND_MAX * 180.0;
        double longitude = (double) rand() / RAND_MAX * 360.0;
        double speed = (double) rand() / RAND_MAX * 50.0 + 10.0;
        double heading = (double) rand() / RAND_MAX * 360.0;

        update_gps(latitude, longitude, speed, heading);
        printf("GPS update: (%lf, %lf) %lf km/h %lf deg\n", latitude, longitude, speed * 1.60934, heading);

        usleep(1e6 / GPS_UPDATE_RATE); // Sleep for the correct amount of time between updates
    }

    print_route();

    return 0;
}