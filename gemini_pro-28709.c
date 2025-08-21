//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point structure
typedef struct {
    double x;
    double y;
} point;

// Define a line structure
typedef struct {
    point p1;
    point p2;
} line;

// Define a rectangle structure
typedef struct {
    point p1;
    point p2;
    point p3;
    point p4;
} rectangle;

// Define a circle structure
typedef struct {
    point center;
    double radius;
} circle;

// Function to create a point
point create_point(double x, double y) {
    point p;
    p.x = x;
    p.y = y;
    return p;
}

// Function to create a line
line create_line(point p1, point p2) {
    line l;
    l.p1 = p1;
    l.p2 = p2;
    return l;
}

// Function to create a rectangle
rectangle create_rectangle(point p1, point p2, point p3, point p4) {
    rectangle r;
    r.p1 = p1;
    r.p2 = p2;
    r.p3 = p3;
    r.p4 = p4;
    return r;
}

// Function to create a circle
circle create_circle(point center, double radius) {
    circle c;
    c.center = center;
    c.radius = radius;
    return c;
}

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

// Function to check if a point is on a line
int is_on_line(point p, line l) {
    return (distance(p, l.p1) + distance(p, l.p2) == distance(l.p1, l.p2));
}

// Function to check if a point is inside a rectangle
int is_inside_rectangle(point p, rectangle r) {
    return (p.x >= r.p1.x && p.x <= r.p2.x && p.y >= r.p1.y && p.y <= r.p2.y);
}

// Function to check if a point is inside a circle
int is_inside_circle(point p, circle c) {
    return (distance(p, c.center) <= c.radius);
}

// Main function
int main() {
    // Create some points
    point p1 = create_point(0, 0);
    point p2 = create_point(1, 0);
    point p3 = create_point(0, 1);
    point p4 = create_point(1, 1);

    // Create a line
    line l = create_line(p1, p2);

    // Create a rectangle
    rectangle r = create_rectangle(p1, p2, p3, p4);

    // Create a circle
    circle c = create_circle(p1, 1);

    // Check if a point is on the line
    printf("Is p1 on the line? %d\n", is_on_line(p1, l));
    printf("Is p3 on the line? %d\n", is_on_line(p3, l));

    // Check if a point is inside the rectangle
    printf("Is p1 inside the rectangle? %d\n", is_inside_rectangle(p1, r));
    printf("Is p3 inside the rectangle? %d\n", is_inside_rectangle(p3, r));

    // Check if a point is inside the circle
    printf("Is p1 inside the circle? %d\n", is_inside_circle(p1, c));
    printf("Is p3 inside the circle? %d\n", is_inside_circle(p3, c));

    return 0;
}