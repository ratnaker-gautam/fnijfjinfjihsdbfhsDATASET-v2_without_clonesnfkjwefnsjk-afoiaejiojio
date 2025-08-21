//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01
#define DEG_TO_RAD 0.01745329251994329577

typedef struct {
    double lat;
    double lon;
} location_t;

typedef struct {
    location_t current;
    location_t destination;
} gps_t;

void init_gps(gps_t* gps) {
    srand(time(NULL));
    gps->current.lat = rand() % 180 - 90;
    gps->current.lon = rand() % 360 - 180;
    gps->destination.lat = gps->current.lat + (rand() % 50 - 25);
    gps->destination.lon = gps->current.lon + (rand() % 50 - 25);
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1 * DEG_TO_RAD) * cos(lat2 * DEG_TO_RAD) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void print_location(location_t loc) {
    printf("%.2f°N %.2f°E\n", loc.lat, loc.lon);
}

int main() {
    gps_t gps;
    init_gps(&gps);

    printf("Current location: ");
    print_location(gps.current);
    printf("Destination: ");
    print_location(gps.destination);

    double distance_m = distance(gps.current.lat, gps.current.lon, gps.destination.lat, gps.destination.lon);
    printf("Distance: %.2f meters\n", distance_m);

    return 0;
}