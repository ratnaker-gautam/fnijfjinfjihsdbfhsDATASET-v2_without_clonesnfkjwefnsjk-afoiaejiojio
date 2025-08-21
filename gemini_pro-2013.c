//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point struct
typedef struct {
    double x;
    double y;
} Point;

// Define a line segment struct
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Define a circle struct
typedef struct {
    Point center;
    double radius;
} Circle;

// Function to check if a point is inside a circle
int is_point_in_circle(Point point, Circle circle) {
    // Calculate the distance between the point and the center of the circle
    double distance = sqrt(pow(point.x - circle.center.x, 2) + pow(point.y - circle.center.y, 2));

    // Check if the distance is less than or equal to the radius of the circle
    return distance <= circle.radius;
}

// Function to check if a line segment intersects a circle
int does_line_segment_intersect_circle(LineSegment lineSegment, Circle circle) {
    // Calculate the distance between the center of the circle and the line segment
    double distance = sqrt(pow(circle.center.x - ((lineSegment.p1.x + lineSegment.p2.x) / 2), 2) + pow(circle.center.y - ((lineSegment.p1.y + lineSegment.p2.y) / 2), 2));

    // Check if the distance is less than or equal to the radius of the circle
    if (distance > circle.radius) {
        return 0;
    }

    // Check if the line segment intersects the circle
    double a = lineSegment.p2.y - lineSegment.p1.y;
    double b = lineSegment.p1.x - lineSegment.p2.x;
    double c = lineSegment.p2.x * lineSegment.p1.y - lineSegment.p1.x * lineSegment.p2.y;
    double discriminant = b * b * circle.center.y * circle.center.y + a * a * circle.center.x * circle.center.x + c * c - a * a * circle.radius * circle.radius - b * b * circle.radius * circle.radius;

    return discriminant >= 0;
}

// Main function
int main() {
    // Define a point
    Point point = {1.0, 2.0};

    // Define a circle
    Circle circle = {{0.0, 0.0}, 3.0};

    // Check if the point is inside the circle
    int is_point_in_circle_result = is_point_in_circle(point, circle);

    // Print the result
    if (is_point_in_circle_result) {
        printf("The point is inside the circle.\n");
    } else {
        printf("The point is outside the circle.\n");
    }

    // Define a line segment
    LineSegment lineSegment = {{0.0, 0.0}, {2.0, 2.0}};

    // Check if the line segment intersects the circle
    int does_line_segment_intersect_circle_result = does_line_segment_intersect_circle(lineSegment, circle);

    // Print the result
    if (does_line_segment_intersect_circle_result) {
        printf("The line segment intersects the circle.\n");
    } else {
        printf("The line segment does not intersect the circle.\n");
    }

    return 0;
}