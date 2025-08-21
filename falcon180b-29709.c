//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.0 // Earth's radius in km
#define DEG2RAD 0.017453292519943295
#define RAD2DEG 57.29577951308232087680

struct point {
    double lat;
    double lon;
};

struct point get_random_location() {
    srand(time(NULL));
    double lat = rand() % 90 - 45;
    double lon = rand() % 180 - 90;
    struct point location = {lat, lon};
    return location;
}

double distance(struct point p1, struct point p2) {
    double dlat = p2.lat - p1.lat;
    double dlon = p2.lon - p1.lon;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(p1.lat * DEG2RAD) * cos(p2.lat * DEG2RAD) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return RADIUS * c;
}

void navigate(struct point start, struct point destination) {
    printf("Starting navigation from (%f, %f) to (%f, %f)\n", start.lat, start.lon, destination.lat, destination.lon);
    double distance_traveled = 0;
    while (distance_traveled < distance(start, destination)) {
        double step_size = 0.001;
        double new_lat = start.lat + (destination.lat - start.lat) * step_size;
        double new_lon = start.lon + (destination.lon - start.lon) * step_size;
        struct point new_location = {new_lat, new_lon};
        double distance_this_step = distance(start, new_location);
        start = new_location;
        distance_traveled += distance_this_step;
    }
    printf("Arrived at destination!\n");
}

int main() {
    srand(time(NULL));
    struct point start = get_random_location();
    struct point destination = get_random_location();
    navigate(start, destination);
    return 0;
}