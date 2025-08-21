//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the latitude and longitude of the starting point
#define START_LAT 40.7128
#define START_LON -74.0060

// Define the latitude and longitude of the destination point
#define DEST_LAT 40.7128
#define DEST_LON -74.0060

// Define the radius of the Earth in kilometers
#define EARTH_RADIUS 6371.01

// Define the maximum number of steps to take
#define MAX_STEPS 1000

// Define the structure for a single step
typedef struct {
    double lat;
    double lon;
    double dist;
} Step;

// Define the function to calculate the distance between two points on the Earth
double distance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Define the function to generate a random step
Step generateStep(double lat, double lon) {
    double dist = rand() % 1000;
    double bearing = rand() % 360;
    double newLat = lat + dist * sin(bearing * M_PI / 180);
    double newLon = lon + dist * cos(bearing * M_PI / 180);
    Step step;
    step.lat = newLat;
    step.lon = newLon;
    step.dist = dist;
    return step;
}

// Define the main function
int main() {
    srand(time(NULL));
    Step path[MAX_STEPS];
    int steps = 0;
    double lat = START_LAT;
    double lon = START_LON;
    while (steps < MAX_STEPS && lat!= DEST_LAT || lon!= DEST_LON) {
        Step step = generateStep(lat, lon);
        path[steps] = step;
        lat = step.lat;
        lon = step.lon;
        steps++;
    }
    printf("Total steps: %d\n", steps);
    printf("Path:\n");
    for (int i = 0; i < steps; i++) {
        printf("Step %d: %.6f, %.6f (%.2f km)\n", i + 1, path[i].lat, path[i].lon, path[i].dist);
    }
    return 0;
}