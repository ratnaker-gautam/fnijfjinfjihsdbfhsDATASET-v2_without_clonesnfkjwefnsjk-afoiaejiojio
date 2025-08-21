//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct point {
    double x;
    double y;
} point;

typedef struct line {
    point p1;
    point p2;
} line;

typedef struct circle {
    point center;
    double radius;
} circle;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is inside a circle
int is_inside_circle(point p, circle c) {
    return distance(p, c.center) <= c.radius;
}

// Function to check if two lines intersect
int do_lines_intersect(line l1, line l2) {
    double denominator = (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) - (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y);
    if (denominator == 0) {
        return 0;  // Lines are parallel
    }
    double ua = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / denominator;
    double ub = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / denominator;
    return ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1;
}

// Function to find the intersection point of two lines
point intersection_point(line l1, line l2) {
    double denominator = (l1.p2.y - l1.p1.y) * (l2.p2.x - l2.p1.x) - (l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y);
    double ua = ((l2.p2.x - l2.p1.x) * (l1.p1.y - l2.p1.y) - (l2.p2.y - l2.p1.y) * (l1.p1.x - l2.p1.x)) / denominator;
    double ub = ((l1.p2.x - l1.p1.x) * (l1.p1.y - l2.p1.y) - (l1.p2.y - l1.p1.y) * (l1.p1.x - l2.p1.x)) / denominator;
    return (point){l1.p1.x + ua * (l1.p2.x - l1.p1.x), l1.p1.y + ua * (l1.p2.y - l1.p1.y)};
}

int main() {
    // Create a circle
    circle c = {{0, 0}, 5};

    // Create two lines
    line l1 = {{0, 0}, {10, 10}};
    line l2 = {{10, 0}, {0, 10}};

    // Check if the lines intersect
    if (do_lines_intersect(l1, l2)) {
        // Find the intersection point
        point p = intersection_point(l1, l2);

        // Check if the intersection point is inside the circle
        if (is_inside_circle(p, c)) {
            printf("The lines intersect inside the circle.\n");
        } else {
            printf("The lines intersect outside the circle.\n");
        }
    } else {
        printf("The lines do not intersect.\n");
    }

    return 0;
}