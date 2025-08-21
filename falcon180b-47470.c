//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Point createPoint(int x, int y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Circle createCircle(int x, int y, double radius) {
    Circle c;
    c.center = createPoint(x, y);
    c.radius = radius;
    return c;
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int isInsideCircle(Point p, Circle c) {
    double d = distance(p, c.center);
    return d <= c.radius;
}

int main() {
    Circle c1 = createCircle(0, 0, 10);
    Circle c2 = createCircle(20, 20, 5);

    Point p1 = createPoint(5, 5);
    Point p2 = createPoint(17, 17);

    printf("Point 1 is inside circle 1: %s\n", isInsideCircle(p1, c1)? "true" : "false");
    printf("Point 2 is inside circle 2: %s\n", isInsideCircle(p2, c2)? "true" : "false");

    return 0;
}