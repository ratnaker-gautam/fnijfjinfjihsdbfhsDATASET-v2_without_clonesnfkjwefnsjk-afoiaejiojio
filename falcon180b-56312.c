//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the latitude and longitude of the starting point
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

// Define the maximum number of iterations for the Haversine formula
#define MAX_ITERATIONS 1000

int main() {
    double lat1, lon1, lat2, lon2;
    double dLat, dLon, a, c, distance;
    int i;

    // Get the current date and time
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    double time_sec = mktime(t);

    // Convert the starting and destination coordinates to radians
    lat1 = START_LAT * PI / 180;
    lon1 = START_LON * PI / 180;
    lat2 = DEST_LAT * PI / 180;
    lon2 = DEST_LON * PI / 180;

    // Calculate the differences in latitude and longitude
    dLat = lat2 - lat1;
    dLon = lon2 - lon1;

    // Calculate the Haversine formula
    a = sin(dLat / 2) * sin(dLat / 2)
        + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = EARTH_RADIUS * c;

    // Output the results
    printf("Starting point: %f, %f\n", lat1, lon1);
    printf("Destination: %f, %f\n", lat2, lon2);
    printf("Distance: %.2f km\n", distance);
    printf("Time: %s\n", asctime(t));

    return 0;
}