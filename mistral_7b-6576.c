//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define DEG_TO_RAD 0.017453292519943295769236907684886127
#define RAD_TO_DEG 57.295779513082320876798193240140226

typedef struct {
    double lat, lon;
} Point;

Point random_point() {
    Point p;
    srand(time(NULL));
    p.lat = (double)rand() / RAND_MAX * 90.0 - 45.0;
    p.lon = (double)rand() / RAND_MAX * 180.0;
    return p;
}

void print_point(Point p) {
    printf("(%5.2f, %5.2f)", p.lat * DEG_TO_RAD, p.lon * DEG_TO_RAD);
}

Point calculate_direction(Point from, Point to) {
    double dx = to.lon - from.lon, dy = to.lat - from.lat;
    double theta = atan2(dy, dx);
    Point dir;
    dir.lat = theta > 0 ? theta : theta + 2 * M_PI;
    dir.lon = fmod(from.lon + atan2(sin(theta) * cos(DEG_TO_RAD * 60.0),
                                    cos(theta) * cos(DEG_TO_RAD * 60.0)) * 180.0 / M_PI, 360.0);
    return dir;
}

int main() {
    Point p1, p2, dir;

    p1 = random_point();
    p2 = random_point();

    printf("\nPoint 1: ");
    print_point(p1);
    printf("\nPoint 2: ");
    print_point(p2);

    dir = calculate_direction(p1, p2);

    printf("\nDirection to Point 2 from Point 1: ");
    print_point(dir);

    return 0;
}