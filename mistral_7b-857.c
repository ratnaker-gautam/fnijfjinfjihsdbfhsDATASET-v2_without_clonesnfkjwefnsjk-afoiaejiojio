//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define PI M_PI
#define EPSILON 0.00001

typedef struct {
    double x, y;
} Point;

void randomizePoint(Point *point) {
    point->x = (double) rand() / RAND_MAX * 100;
    point->y = (double) rand() / RAND_MAX * 100;
}

int isInsideCircle(Point point, Point center, double radius) {
    return pow(point.x - center.x, 2) + pow(point.y - center.y, 2) <= pow(radius, 2);
}

Point findCenter(Point a, Point b, Point c) {
    double x = (a.x + b.x + c.x) / 3.0;
    double y = (a.y + b.y + c.y) / 3.0;
    return (Point){x, y};
}

int main() {
    srand(time(NULL));

    Point a, b, c, center;
    randomizePoint(&a);
    randomizePoint(&b);
    randomizePoint(&c);

    printf("Points A, B, and C have been placed randomly on the plane.\n");
    printf("Their coordinates are:\n");
    printf("Point A: (%lf, %lf)\n", a.x, a.y);
    printf("Point B: (%lf, %lf)\n", b.x, b.y);
    printf("Point C: (%lf, %lf)\n", c.x, c.y);

    center = findCenter(a, b, c);

    double radius;
    do {
        randomizePoint(&a);
        randomizePoint(&b);
        randomizePoint(&c);
        center = findCenter(a, b, c);
        radius = sqrt(pow(center.x - a.x, 2) + pow(center.y - a.y, 2));
    } while (radius > 50);

    printf("The randomly generated points have created a circle with center:\n");
    printf("Center: (%lf, %lf)\n", center.x, center.y);

    printf("And a radius of: %lf\n", radius);

    Point testPoint;
    randomizePoint(&testPoint);

    if (isInsideCircle(testPoint, center, radius)) {
        printf("The point (%lf, %lf) is inside the circle!\n", testPoint.x, testPoint.y);
    } else {
        printf("The point (%lf, %lf) is outside the circle.\n", testPoint.x, testPoint.y);
    }

    return 0;
}