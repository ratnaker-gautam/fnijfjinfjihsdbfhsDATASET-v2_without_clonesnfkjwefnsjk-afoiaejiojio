//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the struct for a point in 2D space
typedef struct {
    float x;
    float y;
} Point;

// Define the struct for a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Define the function to calculate the distance between two points
float distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Define the function to calculate the intersection point of two line segments
Point intersection(LineSegment l1, LineSegment l2) {
    // Calculate the slopes of the two line segments
    float m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    float m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);

    // If the slopes are equal, the line segments are parallel and there is no intersection
    if (m1 == m2) {
        return (Point){-1, -1};
    }

    // Calculate the y-intercept of the first line segment
    float b1 = l1.p1.y - m1 * l1.p1.x;

    // Calculate the y-intercept of the second line segment
    float b2 = l2.p1.y - m2 * l2.p1.x;

    // Calculate the x-coordinate of the intersection point
    float x = (b2 - b1) / (m1 - m2);

    // Calculate the y-coordinate of the intersection point
    float y = m1 * x + b1;

    // Return the intersection point
    return (Point){x, y};
}

// Define the main function
int main() {
    // Define the two line segments
    LineSegment l1 = {{0, 0}, {1, 1}};
    LineSegment l2 = {{0, 1}, {1, 0}};

    // Calculate the intersection point of the two line segments
    Point intersectionPoint = intersection(l1, l2);

    // Print the intersection point
    printf("The intersection point of the two line segments is (%f, %f)\n", intersectionPoint.x, intersectionPoint.y);

    return 0;
}