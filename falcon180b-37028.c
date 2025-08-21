//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double line_length(Line l) {
    return sqrt(pow(l.start.x - l.end.x, 2) + pow(l.start.y - l.end.y, 2));
}

double circle_area(Circle c) {
    return M_PI * pow(c.radius, 2);
}

double circle_circumference(Circle c) {
    return 2 * M_PI * c.radius;
}

int main() {
    Point p1 = {1, 2};
    Point p2 = {4, 6};
    Point p3 = {7, 8};
    Point p4 = {3, 5};
    Point p5 = {5, 7};
    Point p6 = {6, 9};

    Line l1 = {p1, p2};
    Line l2 = {p3, p4};

    Circle c1 = {p5, 5};
    Circle c2 = {p6, 3};

    printf("Distance between p1 and p2: %.2f\n", distance(p1, p2));
    printf("Length of line l1: %.2f\n", line_length(l1));
    printf("Area of circle c1: %.2f\n", circle_area(c1));
    printf("Circumference of circle c1: %.2f\n", circle_circumference(c1));

    return 0;
}