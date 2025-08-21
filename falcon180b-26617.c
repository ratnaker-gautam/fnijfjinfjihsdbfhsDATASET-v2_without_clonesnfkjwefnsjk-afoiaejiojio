//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

Triangle createTriangle(double x1, double y1, double x2, double y2, double x3, double y3) {
    Triangle t;
    t.a.x = x1;
    t.a.y = y1;
    t.b.x = x2;
    t.b.y = y2;
    t.c.x = x3;
    t.c.y = y3;
    return t;
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
}

double area(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    return a + b + c;
}

void printTriangle(Triangle t) {
    printf("Triangle: (%lf, %lf) - (%lf, %lf) - (%lf, %lf)\n", t.a.x, t.a.y, t.b.x, t.b.y, t.c.x, t.c.y);
    printf("Area: %lf\n", area(t));
    printf("Perimeter: %lf\n", perimeter(t));
}

int isTriangle(Triangle t) {
    double a = distance(t.a, t.b);
    double b = distance(t.b, t.c);
    double c = distance(t.c, t.a);
    if (a + b > c && a + c > b && b + c > a) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Triangle t = createTriangle(0, 0, 1, 0, 0, 1);
    printTriangle(t);
    return 0;
}