//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the latitude and longitude of the starting location
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

// Define the maximum speed of the vehicle (in km/h)
#define MAX_SPEED 100

// Define the time interval for updating the location (in seconds)
#define TIME_INTERVAL 1

void move_vehicle(double lat, double lon, double speed) {
    double distance = 0;
    double bearing = 0;
    double distance_per_sec = speed / 3600; // Convert speed from km/h to m/s

    while (distance < 1) {
        double delta_lat = distance_per_sec * cos(bearing);
        double delta_lon = distance_per_sec * sin(bearing);
        lat += delta_lat;
        lon += delta_lon;
        distance = sqrt(pow(lat - START_LAT, 2) + pow(lon - START_LON, 2));
    }

    printf("Vehicle at (%.6f, %.6f)\n", lat, lon);
}

int main() {
    srand(time(NULL));

    double lat = START_LAT;
    double lon = START_LON;

    while (lat < DEST_LAT || lon < DEST_LON) {
        move_vehicle(lat, lon, rand() % MAX_SPEED + 1);
        printf("Waiting %d seconds...\n", TIME_INTERVAL);
        sleep(TIME_INTERVAL);
    }

    printf("Arrived at destination (%.6f, %.6f)\n", DEST_LAT, DEST_LON);

    return 0;
}