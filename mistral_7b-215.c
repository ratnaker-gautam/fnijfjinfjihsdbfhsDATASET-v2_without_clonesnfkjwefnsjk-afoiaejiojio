//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD 0.01745329251994329576923690768488
#define RAD_TO_DEG 57.295779513082320876810030445758

typedef struct {
    double lat;
    double lon;
} Point;

void movePoint(Point *point, double speed, double direction) {
    double dx, dy;

    dx = speed * cos(direction * DEG_TO_RAD);
    dy = speed * sin(direction * DEG_TO_RAD);

    point->lat += dy;
    point->lon += dx;
}

Point createPoint(double lat, double lon) {
    Point point;
    point.lat = lat;
    point.lon = lon;

    return point;
}

double getRandomNumber(double min, double max) {
    srand(time(NULL));
    return (double) rand() / RAND_MAX * (max - min) + min;
}

int main() {
    Point currentPoint;
    double speed = 0.1;
    double direction = getRandomNumber(0, 360);

    currentPoint = createPoint(51.5074, -0.0899);

    printf("Initial position: Lat=%.6f, Lon=%.6f\n", currentPoint.lat, currentPoint.lon);

    for (int i = 0; i < 10; i++) {
        movePoint(&currentPoint, speed, direction);
        printf("Position after %d seconds: Lat=%.6f, Lon=%.6f\n", i + 1, currentPoint.lat, currentPoint.lon);
        sleep(1);
    }

    return 0;
}