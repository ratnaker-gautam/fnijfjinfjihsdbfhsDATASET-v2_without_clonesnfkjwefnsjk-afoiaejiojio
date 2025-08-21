//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

// Define the structure of a point in 2D
typedef struct {
    double x;
    double y;
} Point;

// Define the structure of a line in 2D
typedef struct {
    Point p1;
    Point p2;
} Line;

// Define the structure of a circle in 2D
typedef struct {
    Point center;
    double radius;
} Circle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to check if a point is on a line
int isPointOnLine(Point p, Line l) {
    return (distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2));
}

// Function to check if two lines are parallel
int areLinesParallel(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) ==
           (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if two lines are perpendicular
int areLinesPerpendicular(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.x - l2.p2.x) +
           (l1.p1.y - l1.p2.y) * (l2.p1.y - l2.p2.y) == 0;
}

// Function to check if a point is inside a circle
int isPointInsideCircle(Point p, Circle c) {
    return distance(p, c.center) <= c.radius;
}

// Function to check if two circles are intersecting
int areCirclesIntersecting(Circle c1, Circle c2) {
    return distance(c1.center, c2.center) <= c1.radius + c2.radius;
}

int main() {
    // Define some points, lines, and circles
    Point p1 = {1, 2};
    Point p2 = {3, 4};
    Point p3 = {5, 6};
    Line l1 = {p1, p2};
    Line l2 = {p2, p3};
    Circle c1 = {p1, 2};
    Circle c2 = {p3, 3};

    // Check if p3 is on l1
    if (isPointOnLine(p3, l1)) {
        printf("p3 is on l1\n");
    } else {
        printf("p3 is not on l1\n");
    }

    // Check if l1 and l2 are parallel
    if (areLinesParallel(l1, l2)) {
        printf("l1 and l2 are parallel\n");
    } else {
        printf("l1 and l2 are not parallel\n");
    }

    // Check if l1 and l2 are perpendicular
    if (areLinesPerpendicular(l1, l2)) {
        printf("l1 and l2 are perpendicular\n");
    } else {
        printf("l1 and l2 are not perpendicular\n");
    }

    // Check if p2 is inside c1
    if (isPointInsideCircle(p2, c1)) {
        printf("p2 is inside c1\n");
    } else {
        printf("p2 is not inside c1\n");
    }

    // Check if c1 and c2 are intersecting
    if (areCirclesIntersecting(c1, c2)) {
        printf("c1 and c2 are intersecting\n");
    } else {
        printf("c1 and c2 are not intersecting\n");
    }

    return 0;
}