//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: real-life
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

Triangle create_triangle(double x1, double y1, double x2, double y2, double x3, double y3) {
    Triangle t;
    t.p1.x = x1;
    t.p1.y = y1;
    t.p2.x = x2;
    t.p2.y = y2;
    t.p3.x = x3;
    t.p3.y = y3;
    return t;
}

double calculate_area(Triangle t) {
    double a, b, c, s;
    a = sqrt(pow(t.p2.x - t.p1.x, 2) + pow(t.p2.y - t.p1.y, 2));
    b = sqrt(pow(t.p3.x - t.p1.x, 2) + pow(t.p3.y - t.p1.y, 2));
    c = sqrt(pow(t.p3.x - t.p2.x, 2) + pow(t.p3.y - t.p2.y, 2));
    s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double calculate_perimeter(Triangle t) {
    double a, b, c;
    a = sqrt(pow(t.p2.x - t.p1.x, 2) + pow(t.p2.y - t.p1.y, 2));
    b = sqrt(pow(t.p3.x - t.p1.x, 2) + pow(t.p3.y - t.p1.y, 2));
    c = sqrt(pow(t.p3.x - t.p2.x, 2) + pow(t.p3.y - t.p2.y, 2));
    return a + b + c;
}

int main() {
    Triangle t;
    t = create_triangle(0, 0, 1, 0, 0, 1);
    printf("Area: %lf\n", calculate_area(t));
    printf("Perimeter: %lf\n", calculate_perimeter(t));
    return 0;
}