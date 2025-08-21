//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the structure for a point in 2D space
typedef struct {
    int x;
    int y;
} Point;

// Define a function to calculate the distance between two points
int distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Define a function to calculate the midpoint of two points
Point midpoint(Point p1, Point p2) {
    return (Point) {
        (p1.x + p2.x) / 2,
        (p1.y + p2.y) / 2
    };
}

// Define a function to find the closest point on a line to a point
Point closest_point(Point line_start, Point line_end, Point point) {
    int dx = line_end.x - line_start.x;
    int dy = line_end.y - line_start.y;
    int distance = dx * dx + dy * dy;
    int a = (point.x - line_start.x) * dx + (point.y - line_start.y) * dy;
    int b = dx * (point.x - line_start.x) + dy * (point.y - line_start.y);
    return (Point) {
        line_start.x + (a - b) / distance * dx,
        line_start.y + (a - b) / distance * dy
    };
}

int main() {
    // Define the points to be used in the examples
    Point p1 = {3, 4};
    Point p2 = {6, 8};
    Point p3 = {2, 3};

    // Example 1: Calculate the distance between two points
    printf("The distance between %d, %d and %d, %d is: %d\n", p1.x, p1.y, p2.x, p2.y, distance(p1, p2));

    // Example 2: Calculate the midpoint of two points
    Point mid = midpoint(p1, p2);
    printf("The midpoint of %d, %d and %d, %d is: %d, %d\n", p1.x, p1.y, p2.x, p2.y, mid.x, mid.y);

    // Example 3: Find the closest point on a line to a point
    Point closest = closest_point(p1, p2, p3);
    printf("The closest point on the line %d, %d to %d, %d is: %d, %d\n", p1.x, p1.y, p2.x, p2.y, closest.x, closest.y);

    return 0;
}