//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point struct
typedef struct {
    double x;
    double y;
} point;

// Define a line struct
typedef struct {
    point p1;
    point p2;
} line;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int point_on_line(point p, line l) {
    // Calculate the distance between the point and the line's endpoints
    double d1 = distance(p, l.p1);
    double d2 = distance(p, l.p2);

    // Check if the sum of the distances is equal to the distance between the endpoints
    return (fabs(d1 + d2 - distance(l.p1, l.p2)) < 1e-6);
}

// Function to check if two lines intersect
int lines_intersect(line l1, line l2) {
    // Check if the lines are parallel
    if (fabs(l1.p1.x - l1.p2.x) < 1e-6 && fabs(l2.p1.x - l2.p2.x) < 1e-6) {
        return 0;
    }

    // Calculate the slope of each line
    double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);

    // Check if the slopes are equal
    if (fabs(m1 - m2) < 1e-6) {
        return 0;
    }

    // Calculate the y-intercept of each line
    double b1 = l1.p1.y - m1 * l1.p1.x;
    double b2 = l2.p1.y - m2 * l2.p1.x;

    // Check if the y-intercepts are equal
    if (fabs(b1 - b2) < 1e-6) {
        return 0;
    }

    // Calculate the point of intersection
    double x = (b2 - b1) / (m1 - m2);
    double y = m1 * x + b1;

    // Check if the point of intersection is on both lines
    return point_on_line((point){x, y}, l1) && point_on_line((point){x, y}, l2);
}

int main() {
    // Define two lines
    line l1 = {(point){0, 0}, (point){1, 1}};
    line l2 = {(point){0, 1}, (point){1, 0}};

    // Check if the lines intersect
    if (lines_intersect(l1, l2)) {
        printf("The lines intersect.\n");
    } else {
        printf("The lines do not intersect.\n");
    }

    return 0;
}