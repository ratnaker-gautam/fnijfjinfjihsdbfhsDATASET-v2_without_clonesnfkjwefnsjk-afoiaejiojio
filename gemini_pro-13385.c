//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct point {
    double x;
    double y;
} point;

// Define a line in 2D space
typedef struct line {
    point p1;
    point p2;
} line;

// Define a circle in 2D space
typedef struct circle {
    point center;
    double radius;
} circle;

// Function to check if two points are equal
int point_equal(point p1, point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to calculate the distance between two points
double point_distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int point_on_line(point p, line l) {
    return (point_distance(p, l.p1) + point_distance(p, l.p2) == point_distance(l.p1, l.p2));
}

// Function to check if two lines are parallel
int line_parallel(line l1, line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if two lines are perpendicular
int line_perpendicular(line l1, line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.x - l2.p2.x) + (l1.p1.y - l1.p2.y) * (l2.p1.y - l2.p2.y) == 0;
}

// Function to check if a point is inside a circle
int point_in_circle(point p, circle c) {
    return (point_distance(p, c.center) <= c.radius);
}

// Function to check if two circles are intersecting
int circle_intersect(circle c1, circle c2) {
    return (point_distance(c1.center, c2.center) <= (c1.radius + c2.radius));
}

// Function to find the intersection point of two lines
point line_intersection(line l1, line l2) {
    double x1 = l1.p1.x;
    double y1 = l1.p1.y;
    double x2 = l1.p2.x;
    double y2 = l1.p2.y;
    double x3 = l2.p1.x;
    double y3 = l2.p1.y;
    double x4 = l2.p2.x;
    double y4 = l2.p2.y;

    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (d == 0) return (point){-1, -1}; // Lines are parallel
    
    double xi = ((x3 - x4) * (x1 * y2 - y1 * x2) - (x1 - x2) * (x3 * y4 - y3 * x4)) / d;
    double yi = ((y3 - y4) * (x1 * y2 - y1 * x2) - (y1 - y2) * (x3 * y4 - y3 * x4)) / d;
    
    return (point){xi, yi};
}

int main() {
    // Create some points, lines, and circles
    point p1 = {1, 2};
    point p2 = {3, 4};
    line l1 = {p1, p2};
    circle c1 = {{0, 0}, 5};
    circle c2 = {{2, 2}, 3};

    // Check if two points are equal
    printf("Are points p1 and p2 equal? %s\n", point_equal(p1, p2) ? "Yes" : "No");

    // Calculate the distance between two points
    printf("Distance between p1 and p2: %f\n", point_distance(p1, p2));

    // Check if a point is on a line
    printf("Is point p1 on line l1? %s\n", point_on_line(p1, l1) ? "Yes" : "No");

    // Check if two lines are parallel
    line l2 = {{1, 3}, {3, 5}};
    printf("Are lines l1 and l2 parallel? %s\n", line_parallel(l1, l2) ? "Yes" : "No");

    // Check if two lines are perpendicular
    line l3 = {{1, 3}, {2, 4}};
    printf("Are lines l1 and l3 perpendicular? %s\n", line_perpendicular(l1, l3) ? "Yes" : "No");

    // Check if a point is inside a circle
    printf("Is point p1 inside circle c1? %s\n", point_in_circle(p1, c1) ? "Yes" : "No");

    // Check if two circles are intersecting
    printf("Do circles c1 and c2 intersect? %s\n", circle_intersect(c1, c2) ? "Yes" : "No");

    // Find the intersection point of two lines
    point intersection = line_intersection(l1, l3);
    printf("Intersection point of lines l1 and l3: (%f, %f)\n", intersection.x, intersection.y);

    return 0;
}