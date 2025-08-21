//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: enthusiastic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1, p2, p3;
} Triangle;

Point createPoint(double x, double y) {
    Point point;
    point.x = x;
    point.y = y;
    return point;
}

Triangle createTriangle(Point p1, Point p2, Point p3) {
    Triangle triangle;
    triangle.p1 = p1;
    triangle.p2 = p2;
    triangle.p3 = p3;
    return triangle;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle t) {
    Point p1 = t.p1;
    Point p2 = t.p2;
    Point p3 = t.p3;
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

int main() {
    Point p1 = createPoint(0, 0);
    Point p2 = createPoint(1, 0);
    Point p3 = createPoint(0.5, 0.5);
    Triangle t = createTriangle(p1, p2, p3);
    printf("The area of the triangle is %lf\n", area(t));
    return 0;
}