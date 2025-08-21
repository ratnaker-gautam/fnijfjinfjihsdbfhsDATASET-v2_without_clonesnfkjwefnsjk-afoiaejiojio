//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Point {
    double x;
    double y;
};

struct Line {
    struct Point p1; //line end 
    struct Point p2; //line end
};

// Function to check if two points are equal
int compare_points(struct Point p1, struct Point p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

// Function to check if two lines are parallel
int are_lines_parallel(struct Line l1, struct Line l2) {
    return (l1.p1.x - l1.p2.x) / (l1.p1.y - l1.p2.y) == (l2.p1.x - l2.p2.x) / (l2.p1.y - l2.p2.y);
}

// Function to check if two lines are perpendicular
int are_lines_perpendicular(struct Line l1, struct Line l2) {
    return (l1.p1.x - l1.p2.x) * (l2.p1.y - l2.p2.y) == (l1.p1.y - l1.p2.y) * (l2.p1.x - l2.p2.x);
}

// Function to check if a point lies on a line
int does_point_lie_on_line(struct Point p, struct Line l) {
    return (p.x >= l.p1.x && p.x <= l.p2.x) && (p.y >= l.p1.y && p.y <= l.p2.y);
}

// Function to find the intersection point of two lines
struct Point find_intersection_point(struct Line l1, struct Line l2) {
    struct Point p;
    double x1 = l1.p1.x, y1 = l1.p1.y, x2 = l1.p2.x, y2 = l1.p2.y;
    double x3 = l2.p1.x, y3 = l2.p1.y, x4 = l2.p2.x, y4 = l2.p2.y;
    double d = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    if (d != 0) {
        p.x = ((x1 * y2 - y1 * x2) * (x3 - x4) - (x1 - x2) * (x3 * y4 - y3 * x4)) / d;
        p.y = ((x1 * y2 - y1 * x2) * (y3 - y4) - (y1 - y2) * (x3 * y4 - y3 * x4)) / d;
    }
    return p;
}

int main() {
    // Define two lines
    struct Line l1 = {{1, 2}, {3, 4}};
    struct Line l2 = {{5, 6}, {7, 8}};

    // Check if the lines are parallel
    if (are_lines_parallel(l1, l2)) {
        printf("The lines are parallel.\n");
    } else {
        printf("The lines are not parallel.\n");
    }

    // Check if the lines are perpendicular
    if (are_lines_perpendicular(l1, l2)) {
        printf("The lines are perpendicular.\n");
    } else {
        printf("The lines are not perpendicular.\n");
    }

    // Check if a point lies on a line
    struct Point p = {2, 3};
    if (does_point_lie_on_line(p, l1)) {
        printf("The point lies on the first line.\n");
    } else {
        printf("The point does not lie on the first line.\n");
    }

    // Find the intersection point of two lines
    struct Point intersection_point = find_intersection_point(l1, l2);
    printf("The intersection point of the two lines is (%f, %f).\n", intersection_point.x, intersection_point.y);

    return 0;
}