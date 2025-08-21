//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Point createPoint(double x, double y) {
    Point point;
    point.x = x;
    point.y = y;
    return point;
}

Circle createCircle(double x, double y, double radius) {
    Circle circle;
    circle.center = createPoint(x, y);
    circle.radius = radius;
    return circle;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

int isInsideCircle(Point point, Circle circle) {
    double distanceToCenter = distance(point, circle.center);
    return (distanceToCenter <= circle.radius);
}

int isIntersectingCircle(Circle circle1, Circle circle2) {
    double distanceBetweenCenters = distance(circle1.center, circle2.center);
    double sumOfRadii = circle1.radius + circle2.radius;
    return (distanceBetweenCenters <= sumOfRadii);
}

int main() {
    Circle circle1 = createCircle(0, 0, 5);
    Circle circle2 = createCircle(10, 0, 5);

    Point point = createPoint(5, 0);
    if (isInsideCircle(point, circle1)) {
        printf("Point is inside circle 1\n");
    }
    if (isInsideCircle(point, circle2)) {
        printf("Point is inside circle 2\n");
    }
    if (isIntersectingCircle(circle1, circle2)) {
        printf("Circles are intersecting\n");
    }

    return 0;
}