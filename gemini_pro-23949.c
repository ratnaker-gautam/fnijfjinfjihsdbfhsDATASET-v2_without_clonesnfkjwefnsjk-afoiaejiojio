//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct _Point {
    double x, y;
} Point;

typedef struct _Line {
    Point p1, p2;
} Line;

typedef struct _Circle {
    Point c;
    double r;
} Circle;

double dist(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

double area(Circle c) {
    return M_PI * c.r * c.r;
}

int intersect(Line l1, Line l2) {
    double dx1 = l1.p2.x - l1.p1.x;
    double dy1 = l1.p2.y - l1.p1.y;
    double dx2 = l2.p2.x - l2.p1.x;
    double dy2 = l2.p2.y - l2.p1.y;

    double det = dx1 * dy2 - dx2 * dy1;
    if (det == 0) return 0;  // parallel

    double t1 = (l2.p1.x - l1.p1.x) * dy2 - (l2.p1.y - l1.p1.y) * dx2;
    double t2 = (l1.p1.x - l2.p1.x) * dy1 - (l1.p1.y - l2.p1.y) * dx1;

    return (t1 >= 0 && t1 <= 1) && (t2 >= 0 && t2 <= 1);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {10, 0};
    Line l1 = {p1, p2};

    Point p3 = {5, 5};
    Point p4 = {15, 5};
    Line l2 = {p3, p4};

    if (intersect(l1, l2)) {
        printf("Lines intersect\n");
    } else {
        printf("Lines do not intersect\n");
    }

    Circle c = {p1, 5};
    printf("Area of circle: %f\n", area(c));

    return 0;
}