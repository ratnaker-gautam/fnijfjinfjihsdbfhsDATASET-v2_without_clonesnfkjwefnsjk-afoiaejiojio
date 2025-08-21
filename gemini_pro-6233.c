//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Point {
    double x, y;
};

struct Line {
    struct Point p1, p2;
};

struct Circle {
    struct Point center;
    double radius;
};

// Function to check if two points are equal
int point_equal(struct Point p1, struct Point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to check if two lines are parallel
int line_parallel(struct Line l1, struct Line l2) {
    return ((l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) == (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y));
}

// Function to check if two lines are perpendicular
int line_perpendicular(struct Line l1, struct Line l2) {
    return ((l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) == -(l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y));
}

// Function to check if a point is on a line
int point_on_line(struct Point p, struct Line l) {
    return (fabs((l.p2.y - l.p1.y) * p.x - (l.p2.x - l.p1.x) * p.y + l.p2.x * l.p1.y - l.p2.y * l.p1.x) < 1e-9);
}

// Function to check if two circles are tangent
int circle_tangent(struct Circle c1, struct Circle c2) {
    double distance = sqrt((c1.center.x - c2.center.x) * (c1.center.x - c2.center.x) + (c1.center.y - c2.center.y) * (c1.center.y - c2.center.y));
    return (distance == c1.radius + c2.radius || distance == abs(c1.radius - c2.radius));
}

int main() {
    // Create two points
    struct Point p1 = {0, 0};
    struct Point p2 = {1, 1};

    // Create two lines
    struct Line l1 = {{0, 0}, {1, 1}};
    struct Line l2 = {{1, 0}, {0, 1}};

    // Create two circles
    struct Circle c1 = {{0, 0}, 1};
    struct Circle c2 = {{1, 1}, 1};

    // Check if the points are equal
    printf("Are the points equal? %s\n", point_equal(p1, p2) ? "Yes" : "No");

    // Check if the lines are parallel
    printf("Are the lines parallel? %s\n", line_parallel(l1, l2) ? "Yes" : "No");

    // Check if the lines are perpendicular
    printf("Are the lines perpendicular? %s\n", line_perpendicular(l1, l2) ? "Yes" : "No");

    // Check if the point is on the line
    printf("Is the point on the line? %s\n", point_on_line(p1, l1) ? "Yes" : "No");

    // Check if the circles are tangent
    printf("Are the circles tangent? %s\n", circle_tangent(c1, c2) ? "Yes" : "No");

    return 0;
}