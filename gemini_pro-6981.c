//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct Point {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is inside a circle
int is_inside_circle(Point p, Point c, double r) {
    return distance(p, c) <= r;
}

// Function to check if two circles intersect
int do_circles_intersect(Point c1, double r1, Point c2, double r2) {
    return distance(c1, c2) <= (r1 + r2);
}

// Function to check if a line segment intersects a circle
int does_line_segment_intersect_circle(Point p1, Point p2, Point c, double r) {
    // Calculate the distance from the center of the circle to the line segment
    double dist = distance(c, p1) + distance(c, p2) - distance(p1, p2);
    
    // If the distance is less than or equal to the radius of the circle, then the line segment intersects the circle
    return dist <= r;
}

int main() {
    // Create two points
    Point p1 = {0, 0};
    Point p2 = {4, 0};

    // Create a circle
    Point c = {1, 1};
    double r = 2;

    // Check if the point is inside the circle
    int is_inside = is_inside_circle(p1, c, r);
    if (is_inside) {
        printf("Point is inside the circle\n");
    } else {
        printf("Point is outside the circle\n");
    }

    // Check if the two circles intersect
    int do_intersect = do_circles_intersect(c, r, c, r);
    if (do_intersect) {
        printf("Circles intersect\n");
    } else {
        printf("Circles do not intersect\n");
    }

    // Check if the line segment intersects the circle
    int does_intersect = does_line_segment_intersect_circle(p1, p2, c, r);
    if (does_intersect) {
        printf("Line segment intersects the circle\n");
    } else {
        printf("Line segment does not intersect the circle\n");
    }

    return 0;
}