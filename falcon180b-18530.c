//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

double triangleArea(Triangle t) {
    Point a = t.p1;
    Point b = t.p2;
    Point c = t.p3;
    
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double s = (ab + bc + ca) / 2;

    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

double circleArea(double r) {
    return PI * pow(r, 2);
}

void printTriangle(Triangle t) {
    printf("Triangle with points: (%lf, %lf), (%lf, %lf) and (%lf, %lf)\n", t.p1.x, t.p1.y, t.p2.x, t.p2.y, t.p3.x, t.p3.y);
}

void printCircle(double x, double y, double r) {
    printf("Circle with center at (%lf, %lf) and radius %lf\n", x, y, r);
}

int main() {
    Point p1 = {0, 0};
    Point p2 = {3, 4};
    Point p3 = {6, 0};

    Point c = {3, 0};
    double r = 2;

    Triangle t = {p1, p2, p3};

    double area = triangleArea(t);
    double cArea = circleArea(r);

    printf("Triangle area: %lf\n", area);
    printf("Circle area: %lf\n", cArea);

    return 0;
}