//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point a, b, c;
} Triangle;

Point getPoint() {
    Point p;
    printf("Enter x and y coordinates: ");
    scanf("%lf %lf", &p.x, &p.y);
    return p;
}

Triangle getTriangle() {
    Triangle t;
    t.a = getPoint();
    t.b = getPoint();
    t.c = getPoint();
    return t;
}

double getDistance(Point a, Point b) {
    double d = sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
    return d;
}

double getArea(Triangle t) {
    double area = 0.0;
    Point a = t.a;
    Point b = t.b;
    Point c = t.c;
    double ab = getDistance(a, b);
    double bc = getDistance(b, c);
    double ca = getDistance(c, a);
    area = (ab + bc + ca) / 2.0;
    return area;
}

int main() {
    Triangle t = getTriangle();
    double area = getArea(t);
    printf("The area of the triangle is %.2lf\n", area);
    return 0;
}