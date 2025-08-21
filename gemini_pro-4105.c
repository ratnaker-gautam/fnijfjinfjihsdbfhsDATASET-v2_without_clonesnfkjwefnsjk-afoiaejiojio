//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Structure to represent a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to check if two points are equal
int point_equal(Point p1, Point p2)
{
    return (fabs(p1.x - p2.x) < 1e-6) && (fabs(p1.y - p2.y) < 1e-6);
}

// Function to check if a point is on a line segment
int point_on_line_segment(Point p, LineSegment l)
{
    // Check if the point is between the endpoints of the line segment
    if ((p.x >= l.p1.x && p.x <= l.p2.x) || (p.x >= l.p2.x && p.x <= l.p1.x))
    {
        // Check if the point is collinear with the endpoints of the line segment
        if (fabs((p.y - l.p1.y) * (l.p2.x - l.p1.x) - (p.x - l.p1.x) * (l.p2.y - l.p1.y)) < 1e-6)
        {
            return 1;
        }
    }
    return 0;
}

// Function to check if two line segments intersect
int line_segments_intersect(LineSegment l1, LineSegment l2)
{
    // Check if the endpoints of one line segment are on the other line segment
    if (point_on_line_segment(l1.p1, l2) || point_on_line_segment(l1.p2, l2))
    {
        return 1;
    }

    // Check if the endpoints of the other line segment are on the first line segment
    if (point_on_line_segment(l2.p1, l1) || point_on_line_segment(l2.p2, l1))
    {
        return 1;
    }

    // Check if the line segments intersect using the determinant
    double d1 = (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x);
    double d2 = (l1.p2.x - l1.p1.x) * (l2.p1.y - l1.p1.y) - (l1.p2.y - l1.p1.y) * (l2.p1.x - l1.p1.x);
    double d3 = (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p2.x - l1.p1.x);
    double d4 = (l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x);

    if ((d1 * d2 < 0) && (d3 * d4 < 0))
    {
        return 1;
    }

    return 0;
}

int main()
{
    // Define two line segments
    LineSegment l1 = {{0, 0}, {1, 1}};
    LineSegment l2 = {{0, 1}, {1, 0}};

    // Check if the line segments intersect
    int intersect = line_segments_intersect(l1, l2);

    // Print the result
    printf("Do the line segments intersect? %s\n", intersect ? "Yes" : "No");

    return 0;
}