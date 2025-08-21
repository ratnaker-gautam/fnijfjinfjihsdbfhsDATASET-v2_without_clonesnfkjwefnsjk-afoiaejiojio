//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: inquisitive
#include <stdio.h>
#include <math.h>

// Define a point structure
typedef struct {
    double x;
    double y;
} Point;

// Define a line structure
typedef struct {
    Point p1;
    Point p2;
} Line;

// Define a circle structure
typedef struct {
    Point center;
    double radius;
} Circle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int isPointOnLine(Point p, Line l) {
    double d1 = distance(p, l.p1);
    double d2 = distance(p, l.p2);
    double d3 = distance(l.p1, l.p2);

    // If the sum of the distances from the point to the endpoints of the line is equal to the length of the line, then the point is on the line
    return fabs(d1 + d2 - d3) < 1e-6;
}

// Function to check if a point is inside a circle
int isPointInCircle(Point p, Circle c) {
    double d = distance(p, c.center);

    // If the distance from the point to the center of the circle is less than the radius of the circle, then the point is inside the circle
    return d < c.radius;
}

// Function to check if two lines intersect
int doLinesIntersect(Line l1, Line l2) {
    // Check if the lines are parallel
    if (fabs(l1.p1.x - l1.p2.x) < 1e-6 && fabs(l2.p1.x - l2.p2.x) < 1e-6) {
        return 0;
    }
    if (fabs(l1.p1.y - l1.p2.y) < 1e-6 && fabs(l2.p1.y - l2.p2.y) < 1e-6) {
        return 0;
    }

    // Check if the lines are colinear
    if (isPointOnLine(l1.p1, l2) && isPointOnLine(l1.p2, l2)) {
        return 1;
    }
    if (isPointOnLine(l2.p1, l1) && isPointOnLine(l2.p2, l1)) {
        return 1;
    }

    // Check if the lines intersect
    double x1 = l1.p1.x;
    double y1 = l1.p1.y;
    double x2 = l1.p2.x;
    double y2 = l1.p2.y;
    double x3 = l2.p1.x;
    double y3 = l2.p1.y;
    double x4 = l2.p2.x;
    double y4 = l2.p2.y;

    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    // If the denominator is zero, then the lines are parallel
    if (fabs(d) < 1e-6) {
        return 0;
    }

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / d;
    double u = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / d;

    // If the values of t and u are between 0 and 1, then the lines intersect
    return (t >= 0 && t <= 1) && (u >= 0 && u <= 1);
}

// Function to check if two circles intersect
int doCirclesIntersect(Circle c1, Circle c2) {
    // Check if the circles are concentric
    if (c1.center.x == c2.center.x && c1.center.y == c2.center.y) {
        return 0;
    }

    // Calculate the distance between the centers of the circles
    double d = distance(c1.center, c2.center);

    // If the distance between the centers of the circles is less than the sum of their radii, then the circles intersect
    return d < c1.radius + c2.radius;
}

int main() {
    // Define some points, lines, and circles
    Point p1 = {0, 0};
    Point p2 = {1, 1};
    Point p3 = {2, 2};
    Line l1 = {p1, p2};
    Line l2 = {p2, p3};
    Circle c1 = {{0, 0}, 1};
    Circle c2 = {{1, 1}, 1};

    // Check if the point p3 is on the line l1
    printf("Is point p3 on line l1? %s\n", isPointOnLine(p3, l1) ? "Yes" : "No");

    // Check if the point p3 is inside the circle c1
    printf("Is point p3 inside circle c1? %s\n", isPointInCircle(p3, c1) ? "Yes" : "No");

    // Check if the lines l1 and l2 intersect
    printf("Do lines l1 and l2 intersect? %s\n", doLinesIntersect(l1, l2) ? "Yes" : "No");

    // Check if the circles c1 and c2 intersect
    printf("Do circles c1 and c2 intersect? %s\n", doCirclesIntersect(c1, c2) ? "Yes" : "No");

    return 0;
}