//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: excited
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Data structures to represent points and lines
typedef struct Point {
    double x, y;
} Point;

typedef struct Line {
    Point p1, p2;
} Line;

// Function to check if two points are equal
int pointsEqual(Point p1, Point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to check if two lines are parallel
int linesParallel(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l2.p1.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if two lines are perpendicular
int linesPerpendicular(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.x - l2.p2.x) + (l1.p1.y - l1.p2.y) * (l2.p1.y - l2.p2.y) == 0;
}

// Function to check if two lines intersect
int linesIntersect(Line l1, Line l2) {
    // Check if the lines are parallel
    if (linesParallel(l1, l2)) {
        return 0;
    }

    // Calculate the intersection point
    double x1 = l1.p1.x, y1 = l1.p1.y, x2 = l1.p2.x, y2 = l1.p2.y, x3 = l2.p1.x, y3 = l2.p1.y, x4 = l2.p2.x, y4 = l2.p2.y;
    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    double ua = ((x3 - x4) * (y1 - y3) - (y3 - y4) * (x1 - x3)) / d;
    double ub = ((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / d;

    // Check if the intersection point is on both lines
    return (ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1);
}

// Main function
int main() {
    // Create some points and lines
    Point p1 = {0, 0}, p2 = {1, 1}, p3 = {2, 2}, p4 = {3, 3};
    Line l1 = {p1, p2}, l2 = {p3, p4};

    // Check if the points are equal
    if (pointsEqual(p1, p2)) {
        printf("Hey, the points p1 and p2 are the same point!\n");
    }

    // Check if the lines are parallel
    if (linesParallel(l1, l2)) {
        printf("Wow, the lines l1 and l2 are parallel!\n");
    } else {
        printf("Oh no, the lines l1 and l2 are not parallel!\n");
    }

    // Check if the lines are perpendicular
    if (linesPerpendicular(l1, l2)) {
        printf("Cool, the lines l1 and l2 are perpendicular!\n");
    } else {
        printf("Aww, the lines l1 and l2 are not perpendicular!\n");
    }

    // Check if the lines intersect
    if (linesIntersect(l1, l2)) {
        printf("Yay, the lines l1 and l2 intersect!\n");
    } else {
        printf("Boo, the lines l1 and l2 do not intersect!\n");
    }

    return 0;
}