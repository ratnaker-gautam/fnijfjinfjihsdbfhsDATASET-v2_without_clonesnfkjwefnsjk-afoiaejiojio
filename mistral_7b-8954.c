//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define PI M_PI

typedef struct {
    double latitude, longitude;
} location_t;

typedef struct {
    double heading, speed;
} vehicle_t;

location_t start, destination;
vehicle_t vehicle;

void update_position() {
    double d_lat = fabs(destination.latitude - start.latitude);
    double d_lon = fabs(destination.longitude - start.longitude);
    double d = sqrt(pow(d_lat, 2) + pow(d_lon, 2));

    vehicle.speed = 25.0;
    double time_to_reach = d / vehicle.speed;

    start.latitude += cos(vehicle.heading) * vehicle.speed / 60.0;
    start.longitude += sin(vehicle.heading) * vehicle.speed / 60.0;

    printf("Current position: (%lf, %lf)\n", start.latitude, start.longitude);
    printf("Destination: (%lf, %lf) - Distance: %lf\n", destination.latitude, destination.longitude, d);
    printf("Time to reach destination: %lf minutes\n", time_to_reach);

    if (sqrt(pow(start.latitude - destination.latitude, 2) + pow(start.longitude - destination.longitude, 2)) <= 0.1) {
        printf("Congratulations! You have reached your destination.\n");
        exit(EXIT_SUCCESS);
    }

    double d_heading = atan2(sin(destination.latitude - start.latitude) * cos(vehicle.heading) - cos(destination.latitude - start.latitude) * sin(vehicle.heading), cos(destination.latitude - start.latitude) * cos(vehicle.heading) + sin(destination.latitude - start.latitude) * sin(vehicle.heading));

    vehicle.heading = fmod(d_heading + PI, 2 * PI) - PI;
}

int main() {
    srand(time(NULL));

    start.latitude = rand() % 90 + 10.0;
    start.longitude = rand() % 180 + 10.0;
    destination.latitude = rand() % 90 + 10.0;
    destination.longitude = rand() % 180 + 10.0;

    vehicle.heading = rand() % 360 / 360.0 * 2 * PI;

    while (1) {
        update_position();
        vehicle.speed = 25.0 + rand() % 5;
        sleep(1);
    }

    return 0;
}