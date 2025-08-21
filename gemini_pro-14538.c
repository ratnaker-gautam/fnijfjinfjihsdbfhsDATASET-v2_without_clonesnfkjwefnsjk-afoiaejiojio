//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} point;

typedef struct {
    point p1, p2;
} line;

typedef struct {
    point center;
    double radius;
} circle;

// Function to check if a point is inside a circle
int is_inside_circle(circle c, point p) {
    double dx = p.x - c.center.x;
    double dy = p.y - c.center.y;
    double distance = sqrt(dx * dx + dy * dy);
    return distance <= c.radius;
}

// Function to check if a line intersects a circle
int does_line_intersect_circle(line l, circle c) {
    // Calculate the distance between the line and the circle's center
    double dx = l.p1.x - c.center.x;
    double dy = l.p1.y - c.center.y;
    double distance_line_center = sqrt(dx * dx + dy * dy);

    // If the distance is greater than the radius, the line does not intersect the circle
    if (distance_line_center > c.radius) {
        return 0;
    }

    // Calculate the distance between the line's endpoints and the circle's center
    double dx1 = l.p1.x - c.center.x;
    double dy1 = l.p1.y - c.center.y;
    double distance_p1_center = sqrt(dx1 * dx1 + dy1 * dy1);

    double dx2 = l.p2.x - c.center.x;
    double dy2 = l.p2.y - c.center.y;
    double distance_p2_center = sqrt(dx2 * dx2 + dy2 * dy2);

    // If both endpoints are inside the circle, the line intersects the circle
    if (distance_p1_center <= c.radius && distance_p2_center <= c.radius) {
        return 1;
    }

    // If one endpoint is inside and the other is outside the circle, the line intersects the circle if and only if the distance between the endpoints is greater than the diameter of the circle
    if ((distance_p1_center <= c.radius && distance_p2_center > c.radius) || (distance_p1_center > c.radius && distance_p2_center <= c.radius)) {
        double diameter = 2 * c.radius;
        double distance_endpoints = sqrt((l.p2.x - l.p1.x) * (l.p2.x - l.p1.x) + (l.p2.y - l.p1.y) * (l.p2.y - l.p1.y));
        return distance_endpoints > diameter;
    }

    // Otherwise, the line does not intersect the circle
    return 0;
}

// Function to check if two circles intersect
int do_circles_intersect(circle c1, circle c2) {
    // Calculate the distance between the circles' centers
    double dx = c1.center.x - c2.center.x;
    double dy = c1.center.y - c2.center.y;
    double distance_centers = sqrt(dx * dx + dy * dy);

    // If the distance is greater than the sum of the radii, the circles do not intersect
    if (distance_centers > c1.radius + c2.radius) {
        return 0;
    }

    // If the distance is less than the difference of the radii, the circles intersect
    if (distance_centers < fabs(c1.radius - c2.radius)) {
        return 1;
    }

    // Otherwise, the circles intersect if and only if the sum of the radii is greater than the distance between the centers
    return c1.radius + c2.radius > distance_centers;
}

// Function to find the intersection point of two lines
point find_intersection_point(line l1, line l2) {
    // Calculate the slope and y-intercept of the first line
    double slope1 = (l1.p2.y - l1.p1.y) / (l1.p2.x - l1.p1.x);
    double y_intercept1 = l1.p1.y - slope1 * l1.p1.x;

    // Calculate the slope and y-intercept of the second line
    double slope2 = (l2.p2.y - l2.p1.y) / (l2.p2.x - l2.p1.x);
    double y_intercept2 = l2.p1.y - slope2 * l2.p1.x;

    // If the slopes are equal, the lines are parallel and do not intersect
    if (slope1 == slope2) {
        point no_intersection = {NAN, NAN};
        return no_intersection;
    }

    // Calculate the x-coordinate of the intersection point
    double x = (y_intercept2 - y_intercept1) / (slope1 - slope2);

    // Calculate the y-coordinate of the intersection point
    double y = slope1 * x + y_intercept1;

    // Return the intersection point
    point intersection = {x, y};
    return intersection;
}

int main() {
    // Define a circle
    circle c1 = {
        {0, 0},
        5
    };

    // Define a line
    line l1 = {
        {-5, -5},
        {5, 5}
    };

    // Check if the line intersects the circle
    int does_intersect = does_line_intersect_circle(l1, c1);

    // Print the result
    printf("Does the line intersect the circle? %s\n", does_intersect ? "Yes" : "No");

    return 0;
}