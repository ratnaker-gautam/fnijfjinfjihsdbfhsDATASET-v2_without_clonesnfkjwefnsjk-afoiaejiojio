//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Point structure
typedef struct Point {
    double x;
    double y;
} Point;

// Line structure
typedef struct Line {
    Point p1;
    Point p2;
} Line;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int is_on_line(Point p, Line l) {
    return distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2);
}

// Function to check if two lines are parallel
int are_parallel(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if two lines are perpendicular
int are_perpendicular(Line l1, Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.x - l2.p2.x) + (l1.p1.y - l1.p2.y) * (l2.p1.y - l2.p2.y) == 0;
}

// Function to find the intersection point of two lines
Point intersection(Line l1, Line l2) {
    Point p;
    double x1 = l1.p1.x, y1 = l1.p1.y, x2 = l1.p2.x, y2 = l1.p2.y;
    double x3 = l2.p1.x, y3 = l2.p1.y, x4 = l2.p2.x, y4 = l2.p2.y;
    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (d == 0) return (Point) {-1, -1}; // Lines are parallel
    double xi = ((x3 - x4) * (x1 * y2 - y1 * x2) - (x1 - x2) * (x3 * y4 - y3 * x4)) / d;
    double yi = ((y3 - y4) * (x1 * y2 - y1 * x2) - (y1 - y2) * (x3 * y4 - y3 * x4)) / d;
    p.x = xi;
    p.y = yi;
    return p;
}

// Driver code
int main() {
    // Define two points
    Point p1 = {1, 2};
    Point p2 = {3, 4};

    // Define two lines
    Line l1 = {{0, 0}, {2, 2}};
    Line l2 = {{1, 1}, {3, 3}};

    // Print the distance between the two points
    printf("Distance between the two points: %.2f\n", distance(p1, p2));

    // Check if the point is on the line
    if (is_on_line(p2, l1))
        printf("Point p2 is on the line l1\n");
    else
        printf("Point p2 is not on the line l1\n");

    // Check if the two lines are parallel
    if (are_parallel(l1, l2))
        printf("The two lines are parallel\n");
    else
        printf("The two lines are not parallel\n");

    // Check if the two lines are perpendicular
    if (are_perpendicular(l1, l2))
        printf("The two lines are perpendicular\n");
    else
        printf("The two lines are not perpendicular\n");

    // Find the intersection point of the two lines
    Point p = intersection(l1, l2);
    printf("Intersection point: (%.2f, %.2f)\n", p.x, p.y);

    return 0;
}