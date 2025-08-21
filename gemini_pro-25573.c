//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Point p1, p2, p3;
} Triangle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is on a line
int is_on_line(Point p, Line l) {
    return (fabs(distance(p, l.p1) + distance(p, l.p2) - distance(l.p1, l.p2)) < 1e-9);
}

// Function to check if two lines intersect
int do_intersect(Line l1, Line l2) {
    double d1 = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);
    double d2 = (l1.p2.x - l1.p1.x) * (l2.p1.y - l2.p2.y) - (l1.p2.y - l1.p1.y) * (l2.p1.x - l2.p2.x);
    double d3 = (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x);
    double d4 = (l2.p2.x - l2.p1.x) * (l1.p1.y - l1.p2.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l1.p2.x);
    return ((d1 * d2 < 0) && (d3 * d4 < 0));
}

// Function to check if a point is inside a triangle
int is_inside_triangle(Point p, Triangle t) {
    double A = (t.p2.x - t.p1.x) * (p.y - t.p1.y) - (t.p2.y - t.p1.y) * (p.x - t.p1.x);
    double B = (t.p3.x - t.p2.x) * (p.y - t.p2.y) - (t.p3.y - t.p2.y) * (p.x - t.p2.x);
    double C = (t.p1.x - t.p3.x) * (p.y - t.p3.y) - (t.p1.y - t.p3.y) * (p.x - t.p3.x);
    return ((A > 0 && B > 0 && C > 0) || (A < 0 && B < 0 && C < 0));
}

int main() {
    // Define some points, lines, and triangles
    Point p1 = {0, 0}, p2 = {1, 0}, p3 = {0, 1};
    Line l1 = {p1, p2}, l2 = {p2, p3};
    Triangle t = {p1, p2, p3};

    // Check if the point is on the line
    if (is_on_line(p3, l1)) {
        printf("Point p3 is on the line l1\n");
    } else {
        printf("Point p3 is not on the line l1\n");
    }

    // Check if the lines intersect
    if (do_intersect(l1, l2)) {
        printf("Lines l1 and l2 intersect\n");
    } else {
        printf("Lines l1 and l2 do not intersect\n");
    }

    // Check if the point is inside the triangle
    if (is_inside_triangle(p3, t)) {
        printf("Point p3 is inside the triangle t\n");
    } else {
        printf("Point p3 is not inside the triangle t\n");
    }

    return 0;
}