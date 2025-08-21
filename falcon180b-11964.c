//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

struct point {
    double x;
    double y;
};

struct route {
    int num_points;
    struct point *points;
};

void init_route(struct route *route) {
    route->num_points = 0;
    route->points = NULL;
}

void add_point(struct route *route, double x, double y) {
    route->points = realloc(route->points, sizeof(struct point) * (route->num_points + 1));
    route->points[route->num_points].x = x;
    route->points[route->num_points].y = y;
    route->num_points++;
}

double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    srand(time(NULL));

    struct route route;
    init_route(&route);

    add_point(&route, 0, 0);
    add_point(&route, 10, 0);
    add_point(&route, 10, 10);
    add_point(&route, 0, 10);

    double total_distance = 0;

    for (int i = 0; i < route.num_points - 1; i++) {
        double x1 = route.points[i].x;
        double y1 = route.points[i].y;
        double x2 = route.points[i + 1].x;
        double y2 = route.points[i + 1].y;

        double distance_between_points = distance(x1, y1, x2, y2);
        total_distance += distance_between_points;
    }

    printf("Total distance: %.2f\n", total_distance);

    return 0;
}