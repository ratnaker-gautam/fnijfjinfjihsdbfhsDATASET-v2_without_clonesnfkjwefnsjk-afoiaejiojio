//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} LineSegment;

typedef struct {
    Point center;
    double radius;
} Circle;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is inside a circle
int point_in_circle(Point p, Circle c) {
    return distance(p, c.center) <= c.radius;
}

// Function to check if a line segment intersects a circle
int line_segment_intersects_circle(LineSegment ls, Circle c) {
    // Calculate the distance between the center of the circle and the line segment
    double d = distance(c.center, ls.p1);

    // Check if the distance is less than or equal to the radius of the circle
    if (d <= c.radius) {
        return 1;
    }

    // Calculate the distance between the center of the circle and the line segment
    d = distance(c.center, ls.p2);

    // Check if the distance is less than or equal to the radius of the circle
    if (d <= c.radius) {
        return 1;
    }

    // Calculate the distance between the center of the circle and the midpoint of the line segment
    Point midpoint = { (ls.p1.x + ls.p2.x) / 2, (ls.p1.y + ls.p2.y) / 2 };
    d = distance(c.center, midpoint);

    // Check if the distance is less than or equal to the radius of the circle
    if (d <= c.radius) {
        return 1;
    }

    // Check if the line segment intersects the circle
    return 0;
}

// Function to check if two circles intersect
int circles_intersect(Circle c1, Circle c2) {
    // Calculate the distance between the centers of the circles
    double d = distance(c1.center, c2.center);

    // Check if the distance is less than or equal to the sum of the radii of the circles
    if (d <= c1.radius + c2.radius) {
        return 1;
    }

    // Check if the circles intersect
    return 0;
}

int main() {
    // Create a point
    Point p1 = { 0.0, 0.0 };

    // Create a line segment
    LineSegment ls = { { 0.0, 0.0 }, { 1.0, 1.0 } };

    // Create a circle
    Circle c = { { 0.0, 0.0 }, 1.0 };

    // Check if the point is inside the circle
    if (point_in_circle(p1, c)) {
        printf("The point is inside the circle.\n");
    } else {
        printf("The point is outside the circle.\n");
    }

    // Check if the line segment intersects the circle
    if (line_segment_intersects_circle(ls, c)) {
        printf("The line segment intersects the circle.\n");
    } else {
        printf("The line segment does not intersect the circle.\n");
    }

    // Create another circle
    Circle c2 = { { 1.0, 1.0 }, 1.0 };

    // Check if the two circles intersect
    if (circles_intersect(c, c2)) {
        printf("The two circles intersect.\n");
    } else {
        printf("The two circles do not intersect.\n");
    }

    return 0;
}