//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Point {
    double x, y;
} Point;

typedef struct Line {
    Point p1, p2;
} Line;

typedef struct Circle {
    Point center;
    double radius;
} Circle;

typedef struct Rectangle {
    Point p1, p2;
    double width, height;
} Rectangle;

typedef struct Triangle {
    Point p1, p2, p3;
} Triangle;

int main() {
    // Create a point
    Point p1 = {1.0, 2.0};

    // Create a line
    Line l1 = {{1.0, 2.0}, {3.0, 4.0}};

    // Create a circle
    Circle c1 = {{1.0, 2.0}, 3.0};

    // Create a rectangle
    Rectangle r1 = {{1.0, 2.0}, {3.0, 4.0}, 2.0, 3.0};

    // Create a triangle
    Triangle t1 = {{1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0}};

    // Print the point
    printf("Point p1: (%.2f, %.2f)\n", p1.x, p1.y);

    // Print the line
    printf("Line l1: ((%.2f, %.2f), (%.2f, %.2f))\n", l1.p1.x, l1.p1.y, l1.p2.x, l1.p2.y);

    // Print the circle
    printf("Circle c1: (%.2f, %.2f), r=%.2f\n", c1.center.x, c1.center.y, c1.radius);

    // Print the rectangle
    printf("Rectangle r1: ((%.2f, %.2f), (%.2f, %.2f)), w=%.2f, h=%.2f\n", r1.p1.x, r1.p1.y, r1.p2.x, r1.p2.y, r1.width, r1.height);

    // Print the triangle
    printf("Triangle t1: ((%.2f, %.2f), (%.2f, %.2f), (%.2f, %.2f))\n", t1.p1.x, t1.p1.y, t1.p2.x, t1.p2.y, t1.p3.x, t1.p3.y);

    return 0;
}