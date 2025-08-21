//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A structure to represent a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// A structure to represent a line segment
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// A function to check if two line segments intersect
int doIntersect(LineSegment l1, LineSegment l2)
{
    // Calculate the direction vectors of the two line segments
    Point v1 = {l1.p2.x - l1.p1.x, l1.p2.y - l1.p1.y};
    Point v2 = {l2.p2.x - l2.p1.x, l2.p2.y - l2.p1.y};

    // Calculate the determinant of the matrix formed by the direction vectors
    double determinant = v1.x * v2.y - v1.y * v2.x;

    // If the determinant is zero, the line segments are parallel
    if (determinant == 0) {
        return 0;
    }

    // Calculate the intersection point
    double t1 = ((l2.p1.x - l1.p1.x) * v2.y - (l2.p1.y - l1.p1.y) * v2.x) / determinant;
    double t2 = ((l1.p1.x - l2.p1.x) * v1.y - (l1.p1.y - l2.p1.y) * v1.x) / determinant;

    // Check if the intersection point is on both line segments
    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return 1;
    }

    // Otherwise, the line segments do not intersect
    return 0;
}

int main()
{
    // Define the first line segment
    LineSegment l1 = {
        {0, 0},
        {10, 10}
    };

    // Define the second line segment
    LineSegment l2 = {
        {5, 0},
        {5, 10}
    };

    // Check if the two line segments intersect
    int intersection = doIntersect(l1, l2);

    // Print the result
    if (intersection) {
        printf("The line segments intersect.\n");
    } else {
        printf("The line segments do not intersect.\n");
    }

    return 0;
}