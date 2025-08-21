//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Ada Lovelace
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

Point createPoint(double x, double y) {
    Point point;
    point.x = x;
    point.y = y;
    return point;
}

Triangle createTriangle(Point a, Point b, Point c) {
    Triangle triangle;
    triangle.a = a;
    triangle.b = b;
    triangle.c = c;
    return triangle;
}

double distance(Point a, Point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double area(Triangle triangle) {
    double a = distance(triangle.a, triangle.b);
    double b = distance(triangle.a, triangle.c);
    double c = distance(triangle.b, triangle.c);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

double perimeter(Triangle triangle) {
    double a = distance(triangle.a, triangle.b);
    double b = distance(triangle.a, triangle.c);
    double c = distance(triangle.b, triangle.c);
    return a + b + c;
}

void printTriangle(Triangle triangle) {
    printf("Triangle with points:\n");
    printf("A: (%lf, %lf)\n", triangle.a.x, triangle.a.y);
    printf("B: (%lf, %lf)\n", triangle.b.x, triangle.b.y);
    printf("C: (%lf, %lf)\n", triangle.c.x, triangle.c.y);
    printf("Area: %lf\n", area(triangle));
    printf("Perimeter: %lf\n", perimeter(triangle));
}

int main() {
    Point a = createPoint(0, 0);
    Point b = createPoint(1, 0);
    Point c = createPoint(0, 1);
    Triangle triangle = createTriangle(a, b, c);
    printTriangle(triangle);
    return 0;
}