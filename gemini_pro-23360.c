//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point structure
typedef struct point {
    double x;
    double y;
} point;

// Define a line structure
typedef struct line {
    point p1;
    point p2;
} line;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to calculate the slope of a line
double slope(line l) {
    return (l.p2.y - l.p1.y) / (l.p2.x - l.p1.x);
}

// Function to check if two lines are parallel
int areParallel(line l1, line l2) {
    return slope(l1) == slope(l2);
}

// Function to check if two lines are perpendicular
int arePerpendicular(line l1, line l2) {
    return slope(l1) * slope(l2) == -1;
}

// Function to find the intersection point of two lines
point intersection(line l1, line l2) {
    // Check if the lines are parallel
    if (areParallel(l1, l2)) {
        printf("The lines are parallel and do not intersect.\n");
        exit(1);
    }

    // Calculate the intersection point
    double x = ((l1.p1.x * l1.p2.y - l1.p1.y * l1.p2.x) * (l2.p2.x - l2.p1.x) - (l1.p1.x - l1.p2.x) * (l2.p1.x * l2.p2.y - l2.p1.y * l2.p2.x)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));
    double y = ((l1.p1.x * l1.p2.y - l1.p1.y * l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x * l2.p2.y - l2.p1.y * l2.p2.x)) / ((l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) - (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x));

    // Return the intersection point
    return (point) {x, y};
}

// Main function
int main() {
    // Define two lines
    line l1 = {{1, 2}, {3, 4}};
    line l2 = {{5, 6}, {7, 8}};

    // Check if the lines are parallel
    if (areParallel(l1, l2)) {
        printf("The lines are parallel.\n");
    } else {
        printf("The lines are not parallel.\n");
    }

    // Check if the lines are perpendicular
    if (arePerpendicular(l1, l2)) {
        printf("The lines are perpendicular.\n");
    } else {
        printf("The lines are not perpendicular.\n");
    }

    // Find the intersection point of the lines
    point intersectionPoint = intersection(l1, l2);

    // Print the intersection point
    printf("The intersection point is (%f, %f).\n", intersectionPoint.x, intersectionPoint.y);

    return 0;
}