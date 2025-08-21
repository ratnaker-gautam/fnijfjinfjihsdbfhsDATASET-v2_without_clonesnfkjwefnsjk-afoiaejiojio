//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point struct
typedef struct Point {
    double x;
    double y;
} Point;

// Define a line struct
typedef struct Line {
    Point p1;
    Point p2;
} Line;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is on a line
int is_on_line(Point p, Line l) {
    // Check if the point is between the two points of the line
    if (p.x >= l.p1.x && p.x <= l.p2.x && p.y >= l.p1.y && p.y <= l.p2.y) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if two lines intersect
int do_lines_intersect(Line l1, Line l2) {
    // Check if the lines are parallel
    if (l1.p1.x == l1.p2.x && l2.p1.x == l2.p2.x) {
        return 0;
    } else if (l1.p1.y == l1.p2.y && l2.p1.y == l2.p2.y) {
        return 0;
    }

    // Calculate the slope of the first line
    double m1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);

    // Calculate the slope of the second line
    double m2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);

    // Check if the slopes are equal
    if (m1 == m2) {
        return 0;
    }

    // Calculate the y-intercept of the first line
    double b1 = l1.p1.y - m1 * l1.p1.x;

    // Calculate the y-intercept of the second line
    double b2 = l2.p1.y - m2 * l2.p1.x;

    // Check if the lines intersect
    if (m1 != 0) {
        double x = (b2 - b1) / (m1 - m2);
        double y = m1 * x + b1;
        if (is_on_line((Point){x, y}, l1) && is_on_line((Point){x, y}, l2)) {
            return 1;
        }
    } else {
        double y = (b2 - b1) / (m2 - m1);
        double x = (y - b1) / m1;
        if (is_on_line((Point){x, y}, l1) && is_on_line((Point){x, y}, l2)) {
            return 1;
        }
    }

    return 0;
}

int main() {
    // Create two lines
    Line l1 = {{1, 2}, {3, 4}};
    Line l2 = {{5, 6}, {7, 8}};

    // Check if the lines intersect
    int do_intersect = do_lines_intersect(l1, l2);

    // Print the result
    if (do_intersect) {
        printf("The lines intersect.\n");
    } else {
        printf("The lines do not intersect.\n");
    }

    return 0;
}