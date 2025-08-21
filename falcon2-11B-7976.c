//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LAT_MIN -90
#define LAT_MAX 90
#define LON_MIN -180
#define LON_MAX 180

#define DEG_TO_RAD (M_PI/180)
#define RADIUS_OF_EARTH 6371

typedef struct {
    int lat;
    int lon;
} Coord;

Coord get_coordinate(double lat, double lon) {
    Coord c;
    c.lat = (int)floor(lat * DEG_TO_RAD);
    c.lon = (int)floor(lon * DEG_TO_RAD);
    if (c.lon < LON_MIN) c.lon += 360;
    if (c.lon > LON_MAX) c.lon -= 360;
    return c;
}

double get_distance(Coord c1, Coord c2) {
    double lat1 = c1.lat * DEG_TO_RAD;
    double lon1 = c1.lon * DEG_TO_RAD;
    double lat2 = c2.lat * DEG_TO_RAD;
    double lon2 = c2.lon * DEG_TO_RAD;

    double a = sin(lat1) * sin(lat2) + cos(lat1) * cos(lat2) * cos(lon2 - lon1);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = RADIUS_OF_EARTH * c;
    return distance;
}

int main() {
    srand(time(NULL));

    int num_locations = 10;
    Coord locations[num_locations];

    for (int i = 0; i < num_locations; i++) {
        int lat = rand() % (LAT_MAX - LAT_MIN + 1) + LAT_MIN;
        int lon = rand() % (LON_MAX - LON_MIN + 1) + LON_MIN;
        locations[i] = get_coordinate(lat, lon);
    }

    int num_trips = 10;
    Coord trips[num_trips];

    for (int i = 0; i < num_trips; i++) {
        int from = rand() % num_locations;
        int to = rand() % num_locations;
        trips[i] = get_coordinate(locations[from].lat, locations[from].lon);
    }

    int num_trips_to_print = 3;
    for (int i = 0; i < num_trips_to_print; i++) {
        Coord from = get_coordinate(trips[i].lat, trips[i].lon);
        Coord to = get_coordinate(trips[(i + 1) % num_trips].lat, trips[(i + 1) % num_trips].lon);
        printf("Distance from %d to %d: %f\n", from.lat, to.lat, get_distance(from, to));
    }

    return 0;
}