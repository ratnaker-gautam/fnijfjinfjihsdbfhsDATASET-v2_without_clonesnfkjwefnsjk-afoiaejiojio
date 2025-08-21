//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to check if two points are equal
int are_points_equal(Point p1, Point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to calculate the distance between two points
double distance_between_points(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line segment
int is_point_on_line_segment(Point p, LineSegment ls) {
    // Check if the point is equal to either of the endpoints
    if (are_points_equal(p, ls.p1) || are_points_equal(p, ls.p2)) {
        return 1;
    }

    // Calculate the distance between the point and the endpoints
    double d1 = distance_between_points(p, ls.p1);
    double d2 = distance_between_points(p, ls.p2);

    // Calculate the length of the line segment
    double l = distance_between_points(ls.p1, ls.p2);

    // Check if the sum of the distances to the endpoints is equal to the length of the line segment
    return (fabs(d1 + d2 - l) < 1e-6);
}

// Function to check if two line segments intersect
int do_line_segments_intersect(LineSegment ls1, LineSegment ls2) {
    // Check if the endpoints of one line segment are on the other line segment
    if (is_point_on_line_segment(ls1.p1, ls2) || is_point_on_line_segment(ls1.p2, ls2)) {
        return 1;
    }
    if (is_point_on_line_segment(ls2.p1, ls1) || is_point_on_line_segment(ls2.p2, ls1)) {
        return 1;
    }

    // Calculate the cross product of the vectors formed by the two line segments
    double cp1 = (ls1.p2.x - ls1.p1.x) * (ls2.p2.y - ls2.p1.y) - (ls1.p2.y - ls1.p1.y) * (ls2.p2.x - ls2.p1.x);
    double cp2 = (ls2.p2.x - ls2.p1.x) * (ls1.p2.y - ls1.p1.y) - (ls2.p2.y - ls2.p1.y) * (ls1.p2.x - ls1.p1.x);

    // Check if the cross products have opposite signs
    return (cp1 * cp2 < 0);
}

// Main function
int main() {
    // Define two line segments
    LineSegment ls1 = {{0, 0}, {1, 1}};
    LineSegment ls2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    int intersect = do_line_segments_intersect(ls1, ls2);

    // Print the result
    printf("Do the line segments intersect? %s\n", intersect ? "Yes" : "No");

    return 0;
}