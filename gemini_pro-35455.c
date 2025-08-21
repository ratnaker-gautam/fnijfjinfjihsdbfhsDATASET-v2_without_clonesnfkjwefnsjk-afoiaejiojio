//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: automated
#include <stdio.h>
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

// Function to calculate the distance between two points
double distance(struct Point p1, struct Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is inside a circle
int isInsideCircle(struct Circle c, struct Point p) {
    return distance(c.center, p) <= c.radius;
}

// Function to check if two circles intersect
int doCirclesIntersect(struct Circle c1, struct Circle c2) {
    return distance(c1.center, c2.center) <= c1.radius + c2.radius;
}

// Function to check if a line intersects a circle
int doesLineIntersectCircle(struct Line l, struct Circle c) {
    double dist = fabs((l.p2.y - l.p1.y) * c.center.x - (l.p2.x - l.p1.x) * c.center.y + l.p2.x * l.p1.y - l.p2.y * l.p1.x) / sqrt((l.p2.y - l.p1.y) * (l.p2.y - l.p1.y) + (l.p2.x - l.p1.x) * (l.p2.x - l.p1.x));
    return dist <= c.radius;
}

// Function to check if two lines intersect
int doLinesIntersect(struct Line l1, struct Line l2) {
    double x1 = l1.p1.x, y1 = l1.p1.y, x2 = l1.p2.x, y2 = l1.p2.y;
    double x3 = l2.p1.x, y3 = l2.p1.y, x4 = l2.p2.x, y4 = l2.p2.y;

    double dx1 = x2 - x1, dy1 = y2 - y1, dx2 = x4 - x3, dy2 = y4 - y3;
    double d = dx1 * dy2 - dy1 * dx2;

    if ( fabs(d) < 1e-12 ) {
        return (x1 <= x4 && x4 <= x2) || (x3 <= x1 && x1 <= x4);
    }
    double t = (dy1 * (x3 - x1) - dx1 * (y3 - y1)) / d;
    double u = (dy2 * (x1 - x3) - dx2 * (y1 - y3)) / d;

    return (t >= 0 && t <= 1) && (u >= 0 && u <= 1);
}

// Main function to test the functions
int main() {
    struct Point p1 = {0, 0}, p2 = {10, 10};
    struct Line l = {p1, p2};

    struct Circle c1 = {{5, 5}, 5};

    // Check if a point is inside a circle
    if (isInsideCircle(c1, p1)) {
        printf("Point p1 is inside the circle\n");
    } else {
        printf("Point p1 is outside the circle\n");
    }

    // Check if two circles intersect
    struct Circle c2 = {{10, 10}, 5};
    if (doCirclesIntersect(c1, c2)) {
        printf("Circles c1 and c2 intersect\n");
    } else {
        printf("Circles c1 and c2 do not intersect\n");
    }

    // Check if a line intersects a circle
    if (doesLineIntersectCircle(l, c1)) {
        printf("Line l intersects circle c1\n");
    } else {
        printf("Line l does not intersect circle c1\n");
    }

    // Check if two lines intersect
    struct Line l2 = {{0, 10}, {10, 0}};
    if (doLinesIntersect(l, l2)) {
        printf("Lines l and l2 intersect\n");
    } else {
        printf("Lines l and l2 do not intersect\n");
    }

    return 0;
}