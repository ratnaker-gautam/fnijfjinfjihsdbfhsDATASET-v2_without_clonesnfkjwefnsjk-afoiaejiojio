//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: ultraprecise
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

typedef struct {
    Point p[3];
} Polygon;

typedef struct {
    Point center;
    double radius;
} Circle;

Point add(Point a, Point b) {
    return (Point) { a.x + b.x, a.y + b.y };
}

Point subtract(Point a, Point b) {
    return (Point) { a.x - b.x, a.y - b.y };
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double area(Triangle t) {
    double s = (t.a.x + t.b.x + t.c.x) / 2;
    double area = sqrt(s * (s - t.a.x) * (s - t.b.x) * (s - t.c.x));
    return area / 2;
}

double perimeter(Triangle t) {
    double s = (t.a.x + t.b.x + t.c.x) / 2;
    return sqrt(s * (s - t.a.x) * (s - t.b.x) * (s - t.c.x));
}

double circumference(Circle c) {
    return 2 * PI * c.radius;
}

int is_convex(Polygon p) {
    int n = p.p[0].x;
    for (int i = 1; i < 3; i++) {
        if (p.p[i].x < n) {
            return 0;
        }
        n = p.p[i].x;
    }
    return 1;
}

int main() {
    Point p1 = { 1, 2 };
    Point p2 = { 3, 4 };
    Point p3 = { 5, 6 };
    Triangle t = { p1, p2, p3 };
    printf("Triangle area: %.2f\n", area(t));
    printf("Triangle perimeter: %.2f\n", perimeter(t));

    Point c = { 4, 5 };
    Circle cir = { c, 3 };
    printf("Circle circumference: %.2f\n", circumference(cir));

    Polygon p = { p1, p2, p3 };
    printf("Polygon is convex: %s\n", is_convex(p)? "Yes" : "No");

    return 0;
}