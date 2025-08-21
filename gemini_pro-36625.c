//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point struct
typedef struct point {
    double x;
    double y;
} point;

// Define a line struct
typedef struct line {
    point p1;
    point p2;
} line;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if two lines intersect
int intersect(line l1, line l2) {
    // Calculate the slope of each line
    double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);

    // Check if the slopes are equal
    if (m1 == m2) {
        return 0; // Lines are parallel
    }

    // Calculate the y-intercept of each line
    double b1 = l1.p1.y - m1 * l1.p1.x;
    double b2 = l2.p1.y - m2 * l2.p1.x;

    // Calculate the x-coordinate of the intersection point
    double x = (b2 - b1) / (m1 - m2);

    // Calculate the y-coordinate of the intersection point
    double y = m1 * x + b1;

    // Check if the intersection point is on both lines
    if (x >= l1.p1.x && x <= l1.p2.x && y >= l2.p1.y && y <= l2.p2.y) {
        return 1; // Lines intersect
    } else {
        return 0; // Lines do not intersect
    }
}

// Main function
int main() {
    // Define two lines
    line l1 = {{0, 0}, {1, 1}};
    line l2 = {{0, 1}, {1, 0}};

    // Check if the lines intersect
    int result = intersect(l1, l2);

    // Print the result
    if (result) {
        printf("The lines intersect.\n");
    } else {
        printf("The lines do not intersect.\n");
    }

    return 0;
}