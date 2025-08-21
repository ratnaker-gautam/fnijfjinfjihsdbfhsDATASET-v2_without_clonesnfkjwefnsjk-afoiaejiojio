//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

struct point {
    double latitude;
    double longitude;
};

struct route {
    struct point start;
    struct point end;
};

double distance(struct point p1, struct point p2) {
    double dLat = p2.latitude - p1.latitude;
    double dLon = p2.longitude - p1.longitude;
    double a =
        sin(dLat / 2) * sin(dLat / 2) +
        cos(p1.latitude * PI / 180) *
            cos(p2.latitude * PI / 180) *
            sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void print_route(struct route r) {
    printf("Route:\n");
    printf("Start: %.6f°N, %.6f°E\n", r.start.latitude, r.start.longitude);
    printf("End: %.6f°N, %.6f°E\n", r.end.latitude, r.end.longitude);
    printf("Distance: %.2f km\n", distance(r.start, r.end));
}

int main() {
    srand(time(NULL));

    struct point start, end;
    start.latitude = rand() % 90 - 45;
    start.longitude = rand() % 180 - 90;
    end.latitude = rand() % 90 - 45;
    end.longitude = rand() % 180 - 90;

    struct route r = {start, end};
    print_route(r);

    return 0;
}