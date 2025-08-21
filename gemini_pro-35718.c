//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Point {
    double x;
    double y;
};

struct Line {
    struct Point p1;
    struct Point p2;
};

struct Circle {
    struct Point center;
    double radius;
};

struct Triangle {
    struct Point p1;
    struct Point p2;
    struct Point p3;
};

// Function to calculate the distance between two points
double distance(struct Point p1, struct Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is on a line
int is_on_line(struct Point p, struct Line l) {
    return fabs((l.p2.x - l.p1.x) * (p.y - l.p1.y) - (l.p2.y - l.p1.y) * (p.x - l.p1.x)) < 1e-6;
}

// Function to check if a point is inside a circle
int is_inside_circle(struct Point p, struct Circle c) {
    return distance(p, c.center) < c.radius;
}

// Function to check if a point is inside a triangle
int is_inside_triangle(struct Point p, struct Triangle t) {
    double area = fabs((t.p2.x - t.p1.x) * (t.p3.y - t.p1.y) - (t.p2.y - t.p1.y) * (t.p3.x - t.p1.x)) / 2.0;
    double area1 = fabs((p.x - t.p1.x) * (t.p3.y - t.p1.y) - (p.y - t.p1.y) * (t.p3.x - t.p1.x)) / 2.0;
    double area2 = fabs((t.p2.x - t.p1.x) * (p.y - t.p1.y) - (t.p2.y - t.p1.y) * (p.x - t.p1.x)) / 2.0;
    double area3 = fabs((t.p3.x - t.p1.x) * (p.y - t.p1.y) - (t.p3.y - t.p1.y) * (p.x - t.p1.x)) / 2.0;
    return area == area1 + area2 + area3;
}

int main() {
    // Define some points, lines, circles, and triangles
    struct Point p1 = {0.0, 0.0};
    struct Point p2 = {1.0, 0.0};
    struct Point p3 = {0.0, 1.0};
    struct Line l1 = {p1, p2};
    struct Circle c1 = {p1, 1.0};
    struct Triangle t1 = {p1, p2, p3};

    // Check if the point p1 is on the line l1
    if (is_on_line(p1, l1)) {
        printf("The point p1 is on the line l1.\n");
    } else {
        printf("The point p1 is not on the line l1.\n");
    }

    // Check if the point p1 is inside the circle c1
    if (is_inside_circle(p1, c1)) {
        printf("The point p1 is inside the circle c1.\n");
    } else {
        printf("The point p1 is not inside the circle c1.\n");
    }

    // Check if the point p1 is inside the triangle t1
    if (is_inside_triangle(p1, t1)) {
        printf("The point p1 is inside the triangle t1.\n");
    } else {
        printf("The point p1 is not inside the triangle t1.\n");
    }

    return 0;
}