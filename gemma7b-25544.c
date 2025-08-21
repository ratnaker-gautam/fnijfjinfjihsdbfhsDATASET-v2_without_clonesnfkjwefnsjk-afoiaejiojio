//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 10

typedef struct Point {
    double x;
    double y;
    double z;
} Point;

Point points[MAX_POINTS];

void initPoints() {
    points[0].x = -122.4194;
    points[0].y = 37.7749;
    points[0].z = 10;

    points[1].x = -122.4194;
    points[1].y = 37.7750;
    points[1].z = 20;

    points[2].x = -122.4194;
    points[2].y = 37.7751;
    points[2].z = 30;

    points[3].x = -122.4194;
    points[3].y = 37.7752;
    points[3].z = 40;

    points[4].x = -122.4194;
    points[4].y = 37.7753;
    points[4].z = 50;

    points[5].x = -122.4194;
    points[5].y = 37.7754;
    points[5].z = 60;

    points[6].x = -122.4194;
    points[6].y = 37.7755;
    points[6].z = 70;

    points[7].x = -122.4194;
    points[7].y = 37.7756;
    points[7].z = 80;

    points[8].x = -122.4194;
    points[8].y = 37.7757;
    points[8].z = 90;

    points[9].x = -122.4194;
    points[9].y = 37.7758;
    points[9].z = 100;
}

int main() {
    initPoints();

    for (int i = 0; i < MAX_POINTS; i++) {
        printf("Point %d: x = %.2lf, y = %.2lf, z = %.2lf\n", i + 1, points[i].x, points[i].y, points[i].z);
    }

    return 0;
}