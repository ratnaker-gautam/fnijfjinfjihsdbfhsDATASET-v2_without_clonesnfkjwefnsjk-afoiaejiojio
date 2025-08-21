//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct point {
    double x;
    double y;
} point;

// Define the structure of a line segment
typedef struct line_segment {
    point p1;
    point p2;
} line_segment;

// Define the structure of a circle
typedef struct circle {
    point center;
    double radius;
} circle;

// Function to check if a point is inside a circle
int is_inside_circle(circle c, point p) {
    // Calculate the distance between the point and the center of the circle
    double distance = sqrt(pow(p.x - c.center.x, 2) + pow(p.y - c.center.y, 2));

    // Check if the distance is less than or equal to the radius of the circle
    return distance <= c.radius;
}

// Function to check if two line segments intersect
int do_line_segments_intersect(line_segment l1, line_segment l2) {
    // Calculate the cross product of the two vectors formed by the line segments
    double cross_product = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);

    // Check if the cross product is zero, which indicates that the line segments are parallel
    if (cross_product == 0) {
        return 0;
    }

    // Check if the line segments intersect by checking if the following conditions are met:
    // 1. The line segments are not parallel
    // 2. The line segments intersect at a point that is on both line segments
    return cross_product != 0 && (
        (l1.p1.x <= l2.p2.x && l1.p2.x >= l2.p1.x) ||
        (l1.p1.x >= l2.p2.x && l1.p2.x <= l2.p1.x)
    ) && (
        (l1.p1.y <= l2.p2.y && l1.p2.y >= l2.p1.y) ||
        (l1.p1.y >= l2.p2.y && l1.p2.y <= l2.p1.y)
    );
}

// Function to calculate the area of a triangle
double calculate_triangle_area(point p1, point p2, point p3) {
    // Calculate the lengths of the three sides of the triangle
    double a = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
    double b = sqrt(pow(p2.x - p3.x, 2) + pow(p2.y - p3.y, 2));
    double c = sqrt(pow(p3.x - p1.x, 2) + pow(p3.y - p1.y, 2));

    // Calculate the semiperimeter of the triangle
    double s = (a + b + c) / 2;

    // Calculate the area of the triangle using Heron's formula
    double area = sqrt(s * (s - a) * (s - b) * (s - c));

    return area;
}

int main() {
    // Define a circle
    circle c = {{0, 0}, 1};

    // Define a point
    point p = {1, 1};

    // Check if the point is inside the circle
    int is_inside = is_inside_circle(c, p);

    // Print the result
    printf("The point is %s the circle.\n", is_inside ? "inside" : "outside");

    // Define two line segments
    line_segment l1 = {{0, 0}, {1, 1}};
    line_segment l2 = {{1, 0}, {0, 1}};

    // Check if the line segments intersect
    int do_intersect = do_line_segments_intersect(l1, l2);

    // Print the result
    printf("The line segments %s intersect.\n", do_intersect ? "do" : "do not");

    // Define three points
    point p1 = {0, 0};
    point p2 = {1, 0};
    point p3 = {0, 1};

    // Calculate the area of the triangle
    double area = calculate_triangle_area(p1, p2, p3);

    // Print the result
    printf("The area of the triangle is %f.\n", area);

    return 0;
}