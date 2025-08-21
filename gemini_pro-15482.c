//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} coordinate_t;

typedef struct {
    coordinate_t start;
    coordinate_t end;
} route_t;

void print_coordinate(coordinate_t coordinate) {
    printf("(%lf, %lf)\n", coordinate.latitude, coordinate.longitude);
}

void print_route(route_t route) {
    printf("Start: ");
    print_coordinate(route.start);
    printf("End: ");
    print_coordinate(route.end);
}

double distance_between_coordinates(coordinate_t coordinate1, coordinate_t coordinate2) {
    double delta_latitude = coordinate2.latitude - coordinate1.latitude;
    double delta_longitude = coordinate2.longitude - coordinate1.longitude;
    double a = sin(delta_latitude / 2) * sin(delta_latitude / 2) + cos(coordinate1.latitude) * cos(coordinate2.latitude) * sin(delta_longitude / 2) * sin(delta_longitude / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371 * c;
}

double bearing_between_coordinates(coordinate_t coordinate1, coordinate_t coordinate2) {
    double delta_longitude = coordinate2.longitude - coordinate1.longitude;
    double y = sin(delta_longitude) * cos(coordinate2.latitude);
    double x = cos(coordinate1.latitude) * sin(coordinate2.latitude) - sin(coordinate1.latitude) * cos(coordinate2.latitude) * cos(delta_longitude);
    double bearing = atan2(y, x);
    return (bearing + 2 * PI) * (180 / PI);
}

int main() {
    route_t route;

    // Set the start and end coordinates of the route.
    route.start.latitude = 37.7749;
    route.start.longitude = -122.4194;
    route.end.latitude = 37.7868;
    route.end.longitude = -122.3995;

    // Print the route.
    printf("Route:\n");
    print_route(route);

    // Calculate the distance between the start and end coordinates.
    double distance = distance_between_coordinates(route.start, route.end);

    // Print the distance.
    printf("Distance: %.2f kilometers\n", distance);

    // Calculate the bearing between the start and end coordinates.
    double bearing = bearing_between_coordinates(route.start, route.end);

    // Print the bearing.
    printf("Bearing: %.2f degrees\n", bearing);

    return 0;
}