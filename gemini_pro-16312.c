//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point p1;
    point p2;
} line;

typedef struct {
    point center;
    double radius;
} circle;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to calculate the slope of a line
double slope(line l) {
    return (l.p2.y - l.p1.y) / (l.p2.x - l.p1.x);
}

// Function to calculate the y-intercept of a line
double y_intercept(line l) {
    return l.p1.y - slope(l) * l.p1.x;
}

// Function to determine if two lines are parallel
int are_parallel(line l1, line l2) {
    return slope(l1) == slope(l2);
}

// Function to determine if two lines are perpendicular
int are_perpendicular(line l1, line l2) {
    return slope(l1) * slope(l2) == -1;
}

// Function to calculate the area of a triangle
double triangle_area(point p1, point p2, point p3) {
    return 0.5 * abs((p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y)));
}

// Function to calculate the area of a circle
double circle_area(circle c) {
    return M_PI * pow(c.radius, 2);
}

// Function to calculate the circumference of a circle
double circle_circumference(circle c) {
    return 2 * M_PI * c.radius;
}

// Function to determine if a point is inside a circle
int is_inside_circle(circle c, point p) {
    return distance(c.center, p) <= c.radius;
}

// Function to determine if two circles intersect
int do_circles_intersect(circle c1, circle c2) {
    return distance(c1.center, c2.center) <= c1.radius + c2.radius;
}

int main() {
    // Define some points, lines, and circles
    point p1 = {0, 0};
    point p2 = {1, 1};
    point p3 = {2, 2};
    line l1 = {p1, p2};
    line l2 = {p2, p3};
    circle c1 = {{0, 0}, 1};
    circle c2 = {{1, 1}, 1};

    // Calculate and print some geometric properties
    printf("Distance between p1 and p2: %.2f\n", distance(p1, p2));
    printf("Slope of l1: %.2f\n", slope(l1));
    printf("Y-intercept of l1: %.2f\n", y_intercept(l1));
    printf("Are l1 and l2 parallel? %s\n", are_parallel(l1, l2) ? "Yes" : "No");
    printf("Are l1 and l2 perpendicular? %s\n", are_perpendicular(l1, l2) ? "Yes" : "No");
    printf("Area of triangle formed by p1, p2, and p3: %.2f\n", triangle_area(p1, p2, p3));
    printf("Area of c1: %.2f\n", circle_area(c1));
    printf("Circumference of c1: %.2f\n", circle_circumference(c1));
    printf("Is p1 inside c1? %s\n", is_inside_circle(c1, p1) ? "Yes" : "No");
    printf("Do c1 and c2 intersect? %s\n", do_circles_intersect(c1, c2) ? "Yes" : "No");

    return 0;
}