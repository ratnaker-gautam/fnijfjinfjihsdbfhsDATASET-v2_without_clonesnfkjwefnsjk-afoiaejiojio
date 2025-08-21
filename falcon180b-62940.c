//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: invasive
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

Point rotate(Point p, double theta) {
    Point q;
    q.x = p.x * cos(theta) - p.y * sin(theta);
    q.y = p.x * sin(theta) + p.y * cos(theta);
    return q;
}

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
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

int is_convex(Triangle t) {
    double a = area(t);
    double p = perimeter(t);
    return a / p > 0.5;
}

int main() {
    Point p1, p2, p3;
    scanf("%lf %lf", &p1.x, &p1.y);
    scanf("%lf %lf", &p2.x, &p2.y);
    scanf("%lf %lf", &p3.x, &p3.y);
    Triangle t;
    t.a = p1;
    t.b = p2;
    t.c = p3;
    if (is_convex(t)) {
        printf("Convex\n");
    } else {
        printf("Not convex\n");
    }
    return 0;
}