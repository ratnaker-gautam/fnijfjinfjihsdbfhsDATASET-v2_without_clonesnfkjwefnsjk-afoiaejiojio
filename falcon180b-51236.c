//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LAT_MIN -90
#define LAT_MAX 90
#define LON_MIN -180
#define LON_MAX 180

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.009

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

Coordinate getRandomCoordinate() {
    Coordinate coord;
    coord.latitude = rand() % (LAT_MAX - LAT_MIN + 1) + LAT_MIN;
    coord.longitude = rand() % (LON_MAX - LON_MIN + 1) + LON_MIN;
    return coord;
}

double distance(Coordinate c1, Coordinate c2) {
    double dlat = c2.latitude - c1.latitude;
    double dlon = c2.longitude - c1.longitude;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(c1.latitude * PI / 180) * cos(c2.latitude * PI / 180) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    srand(time(NULL));
    int num_destinations = 5;
    Coordinate current_location = getRandomCoordinate();
    Coordinate destinations[num_destinations];

    for (int i = 0; i < num_destinations; i++) {
        destinations[i] = getRandomCoordinate();
    }

    int num_routes = 0;

    while (num_routes < num_destinations - 1) {
        int source_index = rand() % num_destinations;
        int dest_index = rand() % num_destinations;

        while (dest_index == source_index) {
            dest_index = rand() % num_destinations;
        }

        if (num_routes == 0) {
            current_location = destinations[source_index];
        }

        double distance_to_dest = distance(current_location, destinations[dest_index]);
        printf("Distance to destination %d: %.2f km\n", dest_index + 1, distance_to_dest);
        num_routes++;
    }

    return 0;
}