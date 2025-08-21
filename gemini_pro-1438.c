//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: automated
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

typedef struct rectangle {
    point p1;
    point p2;
    point p3;
    point p4;
} rectangle;

typedef struct triangle {
    point p1;
    point p2;
    point p3;
} triangle;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

// Function to check if a point is inside a circle
int point_in_circle(point p, circle c) {
    return distance(p, c.center) <= c.radius;
}

// Function to check if a point is inside a rectangle
int point_in_rectangle(point p, rectangle r) {
    return (p.x >= r.p1.x && p.x <= r.p2.x) && (p.y >= r.p1.y && p.y <= r.p2.y);
}

// Function to check if a point is inside a triangle
int point_in_triangle(point p, triangle t) {
    double alpha = ((p.y - t.p1.y) * (t.p2.x - t.p1.x) - (p.x - t.p1.x) * (t.p2.y - t.p1.y)) / ((t.p3.y - t.p1.y) * (t.p2.x - t.p1.x) - (t.p3.x - t.p1.x) * (t.p2.y - t.p1.y));
    double beta = ((p.y - t.p2.y) * (t.p3.x - t.p2.x) - (p.x - t.p2.x) * (t.p3.y - t.p2.y)) / ((t.p1.y - t.p2.y) * (t.p3.x - t.p2.x) - (t.p1.x - t.p2.x) * (t.p3.y - t.p2.y));
    double gamma = 1.0 - alpha - beta;
    return alpha >= 0 && beta >= 0 && gamma >= 0;
}

// Function to calculate the area of a triangle
double triangle_area(triangle t) {
    return fabs((t.p1.x * (t.p2.y - t.p3.y) + t.p2.x * (t.p3.y - t.p1.y) + t.p3.x * (t.p1.y - t.p2.y)) / 2.0);
}

// Function to calculate the area of a circle
double circle_area(circle c) {
    return M_PI * c.radius * c.radius;
}

// Function to calculate the area of a rectangle
double rectangle_area(rectangle r) {
    return (r.p2.x - r.p1.x) * (r.p2.y - r.p1.y);
}

// Main function
int main() {
    // Create a point
    point p1 = {1.0, 2.0};

    // Create a line
    line l1 = {{0.0, 0.0}, {10.0, 10.0}};

    // Create a circle
    circle c1 = {{5.0, 5.0}, 3.0};

    // Create a rectangle
    rectangle r1 = {{0.0, 0.0}, {10.0, 0.0}, {10.0, 10.0}, {0.0, 10.0}};

    // Create a triangle
    triangle t1 = {{0.0, 0.0}, {10.0, 0.0}, {0.0, 10.0}};

    // Check if the point is inside the circle
    if (point_in_circle(p1, c1)) {
        printf("The point is inside the circle.\n");
    } else {
        printf("The point is outside the circle.\n");
    }

    // Check if the point is inside the rectangle
    if (point_in_rectangle(p1, r1)) {
        printf("The point is inside the rectangle.\n");
    } else {
        printf("The point is outside the rectangle.\n");
    }

    // Check if the point is inside the triangle
    if (point_in_triangle(p1, t1)) {
        printf("The point is inside the triangle.\n");
    } else {
        printf("The point is outside the triangle.\n");
    }

    // Calculate the area of the triangle
    printf("The area of the triangle is %.2f.\n", triangle_area(t1));

    // Calculate the area of the circle
    printf("The area of the circle is %.2f.\n", circle_area(c1));

    // Calculate the area of the rectangle
    printf("The area of the rectangle is %.2f.\n", rectangle_area(r1));

    return 0;
}