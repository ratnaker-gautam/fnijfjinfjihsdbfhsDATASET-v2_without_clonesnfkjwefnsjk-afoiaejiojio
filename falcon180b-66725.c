//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

struct point {
    double lat;
    double lon;
};

struct point get_current_location() {
    struct point location;
    srand(time(NULL));
    location.lat = rand() % 90 - 45;
    location.lon = rand() % 180 - 90;
    return location;
}

double distance(struct point p1, struct point p2) {
    double dlat = p2.lat - p1.lat;
    double dlon = p2.lon - p1.lon;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(p1.lat) * cos(p2.lat) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void print_route(struct point start, struct point end) {
    printf("Route from %.2f, %.2f to %.2f, %.2f\n", start.lat, start.lon, end.lat, end.lon);
    printf("Distance: %.2f km\n", distance(start, end));
}

int main() {
    struct point start = get_current_location();
    struct point end = get_current_location();

    while (1) {
        print_route(start, end);
        printf("Enter destination (lat,lon): ");
        scanf("%lf,%lf", &end.lat, &end.lon);
        if (distance(start, end) < 1000) {
            printf("You have reached your destination.\n");
            break;
        }
    }

    return 0;
}