//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

typedef struct {
    Point p1, p2, p3;
} Triangle;

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double area(Triangle t) {
    Point p1 = t.p1, p2 = t.p2, p3 = t.p3;
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle t) {
    Point p1 = t.p1, p2 = t.p2, p3 = t.p3;
    double a = distance(p1, p2);
    double b = distance(p2, p3);
    double c = distance(p3, p1);
    return a + b + c;
}

double circumference(Circle c) {
    return 2 * PI * c.radius;
}

double pi() {
    return PI;
}

int main() {
    // Example usage
    Point p1 = {1, 2};
    Point p2 = {3, 4};
    Point p3 = {5, 6};
    Triangle t = {p1, p2, p3};
    printf("Triangle area: %lf\n", area(t));
    printf("Triangle perimeter: %lf\n", perimeter(t));

    Circle c = {p1, 2};
    printf("Circle circumference: %lf\n", circumference(c));

    printf("pi: %lf\n", pi());

    return 0;
}