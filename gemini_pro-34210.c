//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Data structure to represent a point
typedef struct point {
    double x;
    double y;
} point_t;

// Data structure to represent a line segment
typedef struct line_segment {
    point_t p1;
    point_t p2;
} line_segment_t;

// Function to create a new point
point_t create_point(double x, double y) {
    point_t point;
    point.x = x;
    point.y = y;
    return point;
}

// Function to create a new line segment
line_segment_t create_line_segment(point_t p1, point_t p2) {
    line_segment_t line_segment;
    line_segment.p1 = p1;
    line_segment.p2 = p2;
    return line_segment;
}

// Function to check if two points are equal
int are_points_equal(point_t p1, point_t p2) {
    return (p1.x == p2.x) && (p1.y == p2.y);
}

// Function to check if two line segments are equal
int are_line_segments_equal(line_segment_t ls1, line_segment_t ls2) {
    return are_points_equal(ls1.p1, ls2.p1) && are_points_equal(ls1.p2, ls2.p2);
}

// Function to calculate the distance between two points
double distance_between_points(point_t p1, point_t p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to calculate the length of a line segment
double length_of_line_segment(line_segment_t ls) {
    return distance_between_points(ls.p1, ls.p2);
}

// Function to check if two line segments intersect
int do_line_segments_intersect(line_segment_t ls1, line_segment_t ls2) {
    double x1 = ls1.p1.x, y1 = ls1.p1.y, x2 = ls1.p2.x, y2 = ls1.p2.y;
    double x3 = ls2.p1.x, y3 = ls2.p1.y, x4 = ls2.p2.x, y4 = ls2.p2.y;

    double denominator = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    if (denominator == 0) {
        return 0;  // Lines are parallel
    }

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denominator;
    double u = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denominator;

    if (t >= 0 && t <= 1 && u >= 0 && u <= 1) {
        return 1;  // Lines intersect
    }

    return 0;  // Lines do not intersect
}

// Function to find the intersection point of two line segments
point_t find_intersection_point(line_segment_t ls1, line_segment_t ls2) {
    double x1 = ls1.p1.x, y1 = ls1.p1.y, x2 = ls1.p2.x, y2 = ls1.p2.y;
    double x3 = ls2.p1.x, y3 = ls2.p1.y, x4 = ls2.p2.x, y4 = ls2.p2.y;

    double denominator = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denominator;
    double u = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denominator;

    double x = x1 + t * (x2 - x1);
    double y = y1 + t * (y2 - y1);

    return create_point(x, y);
}

// Function to test the geometric algorithms
int main() {
    // Create two points
    point_t p1 = create_point(0, 0);
    point_t p2 = create_point(1, 1);

    // Create two line segments
    line_segment_t ls1 = create_line_segment(p1, p2);
    line_segment_t ls2 = create_line_segment(p2, p1);

    // Check if the two points are equal
    printf("Are the two points equal? %s\n", are_points_equal(p1, p2) ? "Yes" : "No");

    // Check if the two line segments are equal
    printf("Are the two line segments equal? %s\n", are_line_segments_equal(ls1, ls2) ? "Yes" : "No");

    // Calculate the distance between the two points
    printf("Distance between the two points: %.2f\n", distance_between_points(p1, p2));

    // Calculate the length of the line segment
    printf("Length of the line segment: %.2f\n", length_of_line_segment(ls1));

    // Check if the two line segments intersect
    printf("Do the two line segments intersect? %s\n", do_line_segments_intersect(ls1, ls2) ? "Yes" : "No");

    // Find the intersection point of the two line segments
    point_t intersection_point = find_intersection_point(ls1, ls2);
    printf("Intersection point: (%.2f, %.2f)\n", intersection_point.x, intersection_point.y);

    return 0;
}