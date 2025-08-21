//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: single-threaded
#include <stdio.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define the structure of a line segment
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Function to check if a point is on a line segment
int is_on_segment(Point p, LineSegment l) {
    return (p.x >= fmin(l.p1.x, l.p2.x) && p.x <= fmax(l.p1.x, l.p2.x) &&
            p.y >= fmin(l.p1.y, l.p2.y) && p.y <= fmax(l.p1.y, l.p2.y));
}

// Function to check if two line segments intersect
int do_segments_intersect(LineSegment l1, LineSegment l2) {
    // Check if the segments intersect by checking if the four points are on the opposite sides of each other's lines
    if (is_on_segment(l1.p1, l2) || is_on_segment(l1.p2, l2) ||
        is_on_segment(l2.p1, l1) || is_on_segment(l2.p2, l1)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if a point is inside a convex polygon
int is_inside_polygon(Point p, Point *vertices, int num_vertices) {
    // Check if the point is on any of the edges of the polygon
    for (int i = 0; i < num_vertices; i++) {
        LineSegment l = {vertices[i], vertices[(i + 1) % num_vertices]};
        if (is_on_segment(p, l)) {
            return 1;
        }
    }

    // Check if the point is on the same side of all the lines defined by the edges of the polygon
    int sign = 0;
    for (int i = 0; i < num_vertices; i++) {
        LineSegment l = {vertices[i], vertices[(i + 1) % num_vertices]};
        int new_sign = (l.p2.x - l.p1.x) * (p.y - l.p1.y) - (l.p2.y - l.p1.y) * (p.x - l.p1.x);
        if (i == 0) {
            sign = new_sign;
        } else if (sign * new_sign < 0) {
            return 0;
        }
    }

    return 1;
}

int main() {
    // Define the vertices of a convex polygon
    Point vertices[] = {
        {0, 0},
        {1, 0},
        {1, 1},
        {0, 1}
    };
    int num_vertices = sizeof(vertices) / sizeof(vertices[0]);

    // Define a point to check if it is inside the polygon
    Point p = {0.5, 0.5};

    // Check if the point is inside the polygon
    int is_inside = is_inside_polygon(p, vertices, num_vertices);

    // Print the result
    if (is_inside) {
        printf("The point is inside the polygon.\n");
    } else {
        printf("The point is outside the polygon.\n");
    }

    return 0;
}