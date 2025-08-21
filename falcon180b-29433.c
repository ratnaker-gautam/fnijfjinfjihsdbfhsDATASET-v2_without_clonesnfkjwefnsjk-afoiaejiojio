//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point start;
    Point end;
} Route;

void calculate_distance(Route route, double *distance) {
    double dx = route.end.x - route.start.x;
    double dy = route.end.y - route.start.y;

    *distance = sqrt(dx * dx + dy * dy);
}

void calculate_bearing(Route route, double *bearing) {
    double dx = route.end.x - route.start.x;
    double dy = route.end.y - route.start.y;
    double radians = atan2(dy, dx);

    *bearing = radians * (180 / PI);
}

int main() {
    // Define the start and end points of the route
    Point start = { 0, 0 };
    Point end = { 10, 10 };

    // Define the route
    Route route = { start, end };

    // Calculate the distance and bearing of the route
    double distance;
    double bearing;
    calculate_distance(route, &distance);
    calculate_bearing(route, &bearing);

    // Print the results
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);

    return 0;
}