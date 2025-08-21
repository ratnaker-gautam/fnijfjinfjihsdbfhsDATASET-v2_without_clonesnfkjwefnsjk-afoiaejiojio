//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01 // in km

typedef struct {
    double lat;
    double lon;
    double alt;
} Coordinate;

Coordinate current_location;
Coordinate destination;

void get_current_location() {
    current_location.lat = rand() % 91 + -45; // random latitude between -45 and 45 degrees
    current_location.lon = rand() % 181 + -45; // random longitude between -45 and 45 degrees
    current_location.alt = rand() % 1000; // random altitude between 0 and 1000 meters
}

void get_destination() {
    destination.lat = rand() % 91 + -45;
    destination.lon = rand() % 181 + -45;
    destination.alt = rand() % 1000;
}

double distance(Coordinate a, Coordinate b) {
    double d_lat = (b.lat - a.lat) * PI / 180;
    double d_lon = (b.lon - a.lon) * PI / 180;
    double a_sq = sin(d_lat / 2) * sin(d_lat / 2) + cos(a.lat * PI / 180) * cos(b.lat * PI / 180) * sin(d_lon / 2) * sin(d_lon / 2);
    double c_sq = 2 * atan2(sqrt(a_sq), sqrt(1 - a_sq));
    return EARTH_RADIUS * c_sq;
}

void calculate_route() {
    printf("Calculating route...\n");
    double distance_km = distance(current_location, destination) / 1000;
    printf("Distance to destination: %.2f km\n", distance_km);
    printf("Time to destination: %.2f hours\n", distance_km / 90);
}

int main() {
    srand(time(NULL));
    get_current_location();
    get_destination();
    calculate_route();
    return 0;
}