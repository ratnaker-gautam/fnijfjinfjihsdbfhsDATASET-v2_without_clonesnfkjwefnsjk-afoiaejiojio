//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

Point create_point(double x, double y) {
    Point p;
    p.x = x;
    p.y = y;
    return p;
}

Triangle create_triangle(Point a, Point b, Point c) {
    Triangle t;
    t.a = a;
    t.b = b;
    t.c = c;
    return t;
}

double triangle_area(Triangle t) {
    double area = 0.0;
    Point a = t.a;
    Point b = t.b;
    Point c = t.c;
    double ab = sqrt(pow(b.x - a.x, 2.0) + pow(b.y - a.y, 2.0));
    double bc = sqrt(pow(c.x - b.x, 2.0) + pow(c.y - b.y, 2.0));
    double ca = sqrt(pow(a.x - c.x, 2.0) + pow(a.y - c.y, 2.0));
    area = 0.5 * ab * bc * ca;
    return area;
}

double triangle_perimeter(Triangle t) {
    double perimeter = 0.0;
    Point a = t.a;
    Point b = t.b;
    Point c = t.c;
    perimeter = a.x + b.x + c.x;
    perimeter += a.y + b.y + c.y;
    perimeter = perimeter * 2.0;
    return perimeter;
}

int main() {
    Point p1 = create_point(0.0, 0.0);
    Point p2 = create_point(3.0, 0.0);
    Point p3 = create_point(0.0, 4.0);
    Triangle t = create_triangle(p1, p2, p3);
    double area = triangle_area(t);
    double perimeter = triangle_perimeter(t);
    printf("The area of the triangle is %.2lf\n", area);
    printf("The perimeter of the triangle is %.2lf\n", perimeter);
    return 0;
}