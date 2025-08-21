//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point p1;
    point p2;
} line;

typedef struct {
    point p1;
    point p2;
    point p3;
} triangle;

typedef struct {
    point center;
    double radius;
} circle;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int is_on_line(line l, point p) {
    double slope = (l.p2.y - l.p1.y) / (l.p2.x - l.p1.x);
    double y_intercept = l.p1.y - slope * l.p1.x;
    return fabs(p.y - (slope * p.x + y_intercept)) < 1e-6;
}

// Function to check if a point is inside a triangle
int is_inside_triangle(triangle t, point p) {
    double area = fabs((t.p2.x - t.p1.x) * (t.p3.y - t.p1.y) - (t.p3.x - t.p1.x) * (t.p2.y - t.p1.y)) / 2;
    double a1 = fabs((t.p2.x - t.p1.x) * (p.y - t.p1.y) - (p.x - t.p1.x) * (t.p2.y - t.p1.y)) / 2;
    double a2 = fabs((t.p3.x - t.p2.x) * (p.y - t.p2.y) - (p.x - t.p2.x) * (t.p3.y - t.p2.y)) / 2;
    double a3 = fabs((t.p1.x - t.p3.x) * (p.y - t.p3.y) - (p.x - t.p3.x) * (t.p1.y - t.p3.y)) / 2;
    return fabs(area - (a1 + a2 + a3)) < 1e-6;
}

// Function to check if a point is inside a circle
int is_inside_circle(circle c, point p) {
    return distance(c.center, p) < c.radius;
}

int main() {
    // Define some points, lines, triangles, and circles
    point p1 = {0, 0};
    point p2 = {1, 0};
    point p3 = {0, 1};
    line l1 = {p1, p2};
    triangle t1 = {p1, p2, p3};
    circle c1 = {{0.5, 0.5}, 0.5};

    // Check if the point p3 is on the line l1
    if (is_on_line(l1, p3)) {
        printf("The point p3 is on the line l1.\n");
    } else {
        printf("The point p3 is not on the line l1.\n");
    }

    // Check if the point p3 is inside the triangle t1
    if (is_inside_triangle(t1, p3)) {
        printf("The point p3 is inside the triangle t1.\n");
    } else {
        printf("The point p3 is not inside the triangle t1.\n");
    }

    // Check if the point p3 is inside the circle c1
    if (is_inside_circle(c1, p3)) {
        printf("The point p3 is inside the circle c1.\n");
    } else {
        printf("The point p3 is not inside the circle c1.\n");
    }

    return 0;
}