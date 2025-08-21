//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: irregular
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct Point {
    double x;
    double y;
} Point;

typedef struct Line {
    Point p1;
    Point p2;
} Line;

typedef struct Circle {
    Point center;
    double radius;
} Circle;

typedef struct Rectangle {
    Point p1;
    Point p2;
    Point p3;
    Point p4;
} Rectangle;

typedef struct Triangle {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int is_on_line(Point p, Line l) {
    double dx = l.p2.x - l.p1.x;
    double dy = l.p2.y - l.p1.y;

    double t = ((p.x - l.p1.x) * dx + (p.y - l.p1.y) * dy) / (dx * dx + dy * dy);

    return (t >= 0 && t <= 1);
}

// Function to check if a point is inside a circle
int is_inside_circle(Point p, Circle c) {
    return (distance(p, c.center) <= c.radius);
}

// Function to check if a point is inside a rectangle
int is_inside_rectangle(Point p, Rectangle r) {
    return (p.x >= r.p1.x && p.x <= r.p2.x && p.y >= r.p1.y && p.y <= r.p2.y);
}

// Function to check if a point is inside a triangle
int is_inside_triangle(Point p, Triangle t) {
    double alpha = ((t.p2.y - t.p1.y) * (p.x - t.p1.x) - (t.p2.x - t.p1.x) * (p.y - t.p1.y)) / ((t.p2.y - t.p1.y) * (t.p3.x - t.p1.x) - (t.p2.x - t.p1.x) * (t.p3.y - t.p1.y));
    double beta = ((t.p3.y - t.p1.y) * (p.x - t.p1.x) - (t.p3.x - t.p1.x) * (p.y - t.p1.y)) / ((t.p3.y - t.p1.y) * (t.p2.x - t.p1.x) - (t.p3.x - t.p1.x) * (t.p2.y - t.p1.y));
    double gamma = 1.0 - alpha - beta;

    return (alpha >= 0 && beta >= 0 && gamma >= 0);
}

int main() {
    // Initialize some geometric objects
    Point p1 = {0.0, 0.0};
    Point p2 = {1.0, 1.0};
    Line l = {p1, p2};
    Circle c = {{0.5, 0.5}, 0.5};
    Rectangle r = {{0.0, 0.0}, {1.0, 1.0}, {1.0, 0.0}, {0.0, 1.0}};
    Triangle t = {{0.0, 0.0}, {1.0, 0.0}, {0.5, 1.0}};

    // Check if a point is on a line
    printf("Is point (0.5, 0.5) on line (%f, %f) - (%f, %f)? %s\n", l.p1.x, l.p1.y, l.p2.x, l.p2.y, is_on_line(p1, l) ? "Yes" : "No");

    // Check if a point is inside a circle
    printf("Is point (0.5, 0.5) inside circle (%f, %f) with radius %f? %s\n", c.center.x, c.center.y, c.radius, is_inside_circle(p1, c) ? "Yes" : "No");

    // Check if a point is inside a rectangle
    printf("Is point (0.5, 0.5) inside rectangle (%f, %f) - (%f, %f)? %s\n", r.p1.x, r.p1.y, r.p2.x, r.p2.y, is_inside_rectangle(p1, r) ? "Yes" : "No");

    // Check if a point is inside a triangle
    printf("Is point (0.5, 0.5) inside triangle (%f, %f) - (%f, %f) - (%f, %f)? %s\n", t.p1.x, t.p1.y, t.p2.x, t.p2.y, t.p3.x, t.p3.y, is_inside_triangle(p1, t) ? "Yes" : "No");

    return 0;
}