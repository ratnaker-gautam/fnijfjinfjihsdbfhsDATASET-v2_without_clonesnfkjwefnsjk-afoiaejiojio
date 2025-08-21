//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

Point create_point(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);
    double s = (ab + bc + ca) / 2;
    return sqrt(s * (s - ab) * (s - bc) * (s - ca));
}

double perimeter(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);
    return ab + bc + ca;
}

int main() {
    Point a = create_point(0, 0);
    Point b = create_point(3, 4);
    Point c = create_point(6, 0);

    double area_abc = area(a, b, c);
    double perimeter_abc = perimeter(a, b, c);

    printf("Area of triangle ABC: %lf\n", area_abc);
    printf("Perimeter of triangle ABC: %lf\n", perimeter_abc);

    return 0;
}